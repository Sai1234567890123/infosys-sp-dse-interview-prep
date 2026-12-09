"""Infosys SP/DSE voice coach: a FastAPI server between the browser and the Gemini Live API.

The browser streams microphone audio (16 kHz PCM) over a WebSocket. The server forwards it
to Gemini Live, answers the model's tool calls from our question database (kb.py), and sends
back the model's voice (24 kHz PCM), transcripts and the problem cards to show on screen.

Settings (environment variables):
  GOOGLE_CLOUD_PROJECT   GCP project for Vertex AI (Cloud Run sets credentials itself)
  GOOGLE_CLOUD_LOCATION  Vertex AI region for the Live model (default us-central1)
  NEON_LOCATION          Vertex AI region for NEON_MODEL (default global when USE_VERTEX=1)
  LIVE_MODELS            comma list of allowed voice models, first is the default
                         (default gemini-3.8-live,gemini-3.8-live-extended-thinking)
  NEON_MODEL             text model for deep coding answers (default gemini-4-neon)
  NEON_THINKING          thinking level for Neon: low, medium, high (default high)
  GEMINI_API_KEY         use the Gemini Developer API (default route; Cloud Run reads it from Secret Manager)
  USE_VERTEX=1           use Vertex AI with the service account instead of an API key
  APP_PASSCODE           required passcode so strangers can't spend your credits
  VOICE_NAME             prebuilt voice name (default Puck)
  MOCK_LIVE=1            fake model for local testing without any Google account
  INTERVIEW_DIR          where mock-interview records are kept (deploy.sh mounts a Cloud Storage bucket)
  LIVEKIT_URL, LIVEKIT_API_KEY, LIVEKIT_API_SECRET
                         turn on the LiveKit voice interviewer (worker/interviewer.py) for resume interviews
  LIVEKIT_AGENT          the worker's agent name (default vc-interviewer)
"""
import asyncio, datetime, json, logging, os, hmac, secrets, time
from pathlib import Path

from fastapi import FastAPI, WebSocket, WebSocketDisconnect, Header, HTTPException, Request
from fastapi.middleware.cors import CORSMiddleware
from fastapi.responses import FileResponse, JSONResponse
from fastapi.staticfiles import StaticFiles

from kb import KB
from prompts import system_prompt, TOOLS, LANGS
import interviews, resumes

log = logging.getLogger('coach')
logging.basicConfig(level=logging.INFO, format='%(asctime)s %(levelname)s %(message)s')

WEB = Path(__file__).resolve().parent.parent / 'web'
kb = KB()
PASSCODE = os.environ.get('APP_PASSCODE', '')
MODELS = [m.strip() for m in os.environ.get('LIVE_MODELS', 'gemini-3.8-live,gemini-3.8-live-extended-thinking').split(',') if m.strip()]
MODEL = MODELS[0]
NEON = os.environ.get('NEON_MODEL', 'gemini-4-neon')
NEON_THINKING = os.environ.get('NEON_THINKING', 'high')
LOCATION = os.environ.get('GOOGLE_CLOUD_LOCATION', 'us-central1')
NEON_LOCATION = os.environ.get('NEON_LOCATION') or ('global' if (os.environ.get('USE_VERTEX') == '1' or not os.environ.get('GEMINI_API_KEY')) else LOCATION)
VOICE = os.environ.get('VOICE_NAME', 'Puck')
MOCK = os.environ.get('MOCK_LIVE') == '1'
LK_URL = os.environ.get('LIVEKIT_URL', '')
LK_KEY = os.environ.get('LIVEKIT_API_KEY', '')
LK_SECRET = os.environ.get('LIVEKIT_API_SECRET', '')
LK_AGENT = os.environ.get('LIVEKIT_AGENT', 'vc-interviewer')
LIVEKIT = bool(LK_URL and LK_KEY and LK_SECRET)

import inspect
app = FastAPI(title='Infosys voice coach')
_cors_kw = dict(allow_origins=['*'], allow_methods=['*'], allow_headers=['*'])
if 'allow_private_network' in inspect.signature(CORSMiddleware.__init__).parameters:
    _cors_kw['allow_private_network'] = True
app.add_middleware(CORSMiddleware, **_cors_kw)


@app.middleware('http')
async def add_private_network_header(request, call_next):
    resp = await call_next(request)
    resp.headers.setdefault('Access-Control-Allow-Private-Network', 'true')
    return resp


def check(code):
    if not PASSCODE:
        return MOCK  # refuse to run open on the internet without a passcode
    return hmac.compare_digest((code or '').encode(), PASSCODE.encode())


@app.get('/')
def index():
    return FileResponse(WEB / 'index.html')


app.mount('/static', StaticFiles(directory=WEB), name='static')
GUIDE = WEB.parent / 'guide'
if GUIDE.is_dir() and (GUIDE / 'index.html').is_file():
    app.mount('/guide', StaticFiles(directory=GUIDE, html=True), name='guide')


@app.get('/api/info')
def info():
    return {'model': 'mock' if MOCK else MODEL, 'models': MODELS, 'neon': NEON, 'built': kb.built, 'counts': kb.counts,
            'labels': kb.labels, 'total': len(kb.docs), 'passcode_set': bool(PASSCODE), 'livekit': LIVEKIT}


@app.get('/api/search')
def search(q: str, source: str | None = None, k: int = 20, x_passcode: str | None = Header(None)):
    if not check(x_passcode):
        raise HTTPException(401, 'wrong passcode')
    return [{key: d.get(key) for key in ('id', 'src', 'title', 'rating', 'patterns', 'brief')}
            for d in kb.search(q, k=min(k, 50), source=source or None)]


@app.get('/api/problem/{pid}')
def problem(pid: str, x_passcode: str | None = Header(None)):
    if not check(x_passcode):
        raise HTTPException(401, 'wrong passcode')
    d = kb.get(pid)
    if not d:
        raise HTTPException(404, 'not found')
    return kb.card(d)


@app.get('/api/check')
async def check_models(x_passcode: str | None = Header(None)):
    """Tries each model once so the user can see what their key/project can use."""
    if not check(x_passcode):
        raise HTTPException(401, 'wrong passcode')
    if MOCK:
        return {'backend': 'mock', 'results': []}
    out = []
    try:
        from google.genai import types
        r = await asyncio.wait_for(make_client(NEON_LOCATION).aio.models.generate_content(
            model=NEON, contents='Reply with the single word OK.',
            config=types.GenerateContentConfig(thinking_config=types.ThinkingConfig(thinking_level='low'))), 60)
        out.append({'model': NEON, 'ok': True, 'detail': ((r.text or '').strip()[:40] or 'ok')})
    except Exception as e:
        out.append({'model': NEON, 'ok': False, 'detail': f'{type(e).__name__}: {e}'[:300]})
    from google.genai import types
    live_client = make_client(LOCATION)
    for m in MODELS:
        try:
            async def probe():
                async with live_client.aio.live.connect(model=m, config=types.LiveConnectConfig(response_modalities=['AUDIO'])):
                    return True
            await asyncio.wait_for(probe(), 30)
            out.append({'model': m, 'ok': True, 'detail': 'live session opened'})
        except Exception as e:
            out.append({'model': m, 'ok': False, 'detail': f'{type(e).__name__}: {e}'[:300]})
    backend = f'vertex ({LOCATION}, brain={NEON_LOCATION})' if use_vertex() else 'gemini-api'
    return {'backend': backend, 'results': out}


# ---------------------------------------------------------------- mock interviews

def need(code):
    if not check(code):
        raise HTTPException(401, 'wrong passcode')


def _get_interview(iid):
    try:
        return interviews.load(iid)
    except KeyError:
        raise HTTPException(404, 'interview not found')


# ---------------------------------------------------------------- resumes: upload -> roast / improve / interview

def _get_resume(rid):
    try:
        return resumes.load(rid)
    except KeyError:
        raise HTTPException(404, 'resume not found')


@app.post('/api/resumes')
async def upload_resume(request: Request, x_passcode: str | None = Header(None), x_filename: str | None = Header(None)):
    """The file goes to the object store first (the private bucket), then its text is extracted."""
    need(x_passcode)
    data = await request.body()
    try:
        rec = resumes.create(data, x_filename, request.headers.get('content-type', ''))
    except ValueError as e:
        raise HTTPException(422, str(e))
    return resumes.public(rec)


@app.get('/api/resumes/{rid}')
def get_resume(rid: str, x_passcode: str | None = Header(None)):
    need(x_passcode)
    return resumes.public(_get_resume(rid))


@app.delete('/api/resumes/{rid}')
def delete_resume(rid: str, x_passcode: str | None = Header(None)):
    need(x_passcode)
    _get_resume(rid)
    resumes.delete(rid)
    return {'deleted': rid}


@app.post('/api/resumes/{rid}/{action}')
async def resume_action(rid: str, action: str, x_passcode: str | None = Header(None)):
    need(x_passcode)
    if action not in ('roast', 'improve'):
        raise HTTPException(404, 'unknown action')
    rec = _get_resume(rid)
    fn = resumes.roast if action == 'roast' else resumes.improve
    try:
        return await fn(rec, None if MOCK else make_client(NEON_LOCATION), NEON, mock=MOCK)
    except Exception as e:
        log.exception('resume %s failed', action)
        raise HTTPException(502, f'Neon could not {action} the resume: {type(e).__name__}: {e}'[:400])


@app.post('/api/interviews')
async def create_interview(request: Request, x_passcode: str | None = Header(None)):
    """Step 1 (pre-interview): save the setup and plan the questions (from our DSA database, or from the resume)."""
    need(x_passcode)
    body = await request.json()
    setup = interviews.clean_setup(body)
    plan, rid = None, None
    if setup['kind'] == 'resume':
        res = _get_resume(body.get('resume_id', ''))
        rid = res['id']
        try:
            plan = await resumes.plan_interview(res, setup['questions'], interviews.TRACKS[setup['track']], setup['about'],
                                                None if MOCK else make_client(NEON_LOCATION), NEON, mock=MOCK,
                                                style=setup['style'])
        except Exception as e:
            log.exception('interview plan failed')
            raise HTTPException(502, f'Could not plan the interview: {type(e).__name__}: {e}'[:400])
    rec = interviews.create(kb, setup, plan, rid)
    return {'id': rec['id'], 'kind': rec['kind'], 'setup': rec['setup'], 'questions': [q['title'] for q in rec['questions']]}


@app.get('/api/interviews')
def list_interviews(x_passcode: str | None = Header(None)):
    need(x_passcode)
    return interviews.history()


@app.get('/api/interviews/{iid}')
def get_interview(iid: str, x_passcode: str | None = Header(None)):
    need(x_passcode)
    rec = _get_interview(iid)
    out = {k: rec[k] for k in ('id', 'created', 'status', 'setup', 'messages', 'code', 'hints', 'started', 'ended', 'result')}
    out['kind'] = interviews.kind_of(rec)
    out['engine'] = rec.get('engine', 'gemini')
    out['worker_state'] = rec.get('worker_state')
    out['answers'] = rec.get('answers', [])
    # the questions' notes are only shown once the interview is over
    if out['kind'] == 'resume':
        out['questions'] = [{'id': q['id'], 'title': q['title'], 'quote': q.get('quote', '')} for q in rec['questions']]
    else:
        out['questions'] = [kb.card(kb.get(q['id'])) if rec['status'] == 'done' and kb.get(q['id']) else
                            {'id': q['id'], 'title': q['title']} for q in rec['questions']]
    return out


@app.post('/api/interviews/{iid}/end')
async def end_interview(iid: str, x_passcode: str | None = Header(None)):
    """Steps 3 and 4: close the interview and have a separate model grade the whole transcript."""
    need(x_passcode)
    rec = _get_interview(iid)
    try:
        rec = await interviews.evaluate(rec, kb, None if MOCK else make_client(NEON_LOCATION), NEON, mock=MOCK)
    except Exception as e:
        log.exception('evaluation failed')
        raise HTTPException(502, f'Could not grade the interview: {type(e).__name__}: {e}'[:400])
    return get_interview(iid, x_passcode)


# ---------------------------------------------------------------- LiveKit voice interviewer (Honu design)
# The browser joins a LiveKit room with a token from here. The token also dispatches our worker
# (worker/interviewer.py) into the room, with a one-time key that lets it read the plan and save answers.

@app.post('/api/interviews/{iid}/room')
def interview_room(iid: str, x_passcode: str | None = Header(None)):
    need(x_passcode)
    if not LIVEKIT:
        raise HTTPException(503, 'The LiveKit interviewer is not set up on this server (LIVEKIT_* settings).')
    rec = _get_interview(iid)
    if interviews.kind_of(rec) != 'resume':
        raise HTTPException(400, 'The LiveKit interviewer runs resume interviews.')
    if rec['status'] == 'done':
        raise HTTPException(409, 'This interview is already finished.')
    from livekit import api as lk
    rec['engine'] = 'livekit'
    rec['identity'] = rec.get('identity') or f'candidate-{iid[:12]}'
    rec['worker_key'] = rec.get('worker_key') or secrets.token_urlsafe(24)
    rec.setdefault('answers', [])
    if rec.get('worker_state') in (None, 'left', 'failed'):
        rec['worker_state'] = 'waiting'
    interviews.save(rec)
    room = f'vc-{iid}'
    token = (lk.AccessToken(LK_KEY, LK_SECRET).with_identity(rec['identity']).with_name('Candidate')
             .with_grants(lk.VideoGrants(room_join=True, room=room, can_publish=True, can_subscribe=True, can_publish_data=True))
             .with_room_config(lk.RoomConfiguration(agents=[lk.RoomAgentDispatch(
                 agent_name=LK_AGENT, metadata=json.dumps({'id': iid, 'key': rec['worker_key']}))]))
             .with_ttl(datetime.timedelta(hours=2)).to_jwt())
    return {'url': LK_URL, 'token': token, 'room': room, 'identity': rec['identity']}


def _worker_rec(iid, authorization):
    rec = _get_interview(iid)
    key = rec.get('worker_key') or ''
    given = (authorization or '').removeprefix('Bearer ').strip()
    if not key or not hmac.compare_digest(given.encode(), key.encode()):
        raise HTTPException(401, 'bad worker key')
    return rec


@app.get('/api/interviews/{iid}/worker')
def worker_plan(iid: str, authorization: str | None = Header(None)):
    rec = _worker_rec(iid, authorization)
    return {'identity': rec['identity'], 'minutes': rec['setup']['minutes'], 'lang': rec['setup'].get('lang', 'en'),
            'questions': [{'text': q['title'], 'topic': q.get('topic', ''), 'quote': q.get('quote', '')} for q in rec['questions']],
            'answers': rec.get('answers', []),
            'greeting': f"Hi, I'm your interviewer. We have {len(rec['questions'])} questions about your resume. "
                        "Take your time, and say next question whenever you want to move on. Let's start. "}


@app.post('/api/interviews/{iid}/worker')
async def worker_event(iid: str, request: Request, authorization: str | None = Header(None)):
    rec = _worker_rec(iid, authorization)
    body = await request.json()
    if 'state' in body:
        rec['worker_state'] = str(body['state'])[:20]
        if body['state'] == 'started' and rec['status'] == 'pre':
            rec['status'], rec['started'] = 'in_progress', time.time()
        interviews.save(rec)
        return {'ok': True}
    index, text = int(body.get('index', -1)), str(body.get('text', ''))[:7000].strip()
    answers = rec.setdefault('answers', [])
    if 0 <= index < len(answers) and answers[index] == text:
        return {'saved': True}  # a retried save
    if index != len(answers) or index >= len(rec['questions']) or not text or rec['status'] == 'done':
        raise HTTPException(409, 'unexpected answer index')
    answers.append(text)
    t = round(time.time() - (rec.get('started') or time.time()))
    rec['messages'] += [{'who': 'interviewer', 'text': rec['questions'][index]['title'], 't': t},
                        {'who': 'candidate', 'text': text, 't': t}]
    rec['current'] = len(answers)
    interviews.save(rec)
    return {'saved': True}


@app.get('/healthz')
def health():
    return {'ok': True}


# ---------------------------------------------------------------- tools the model can call

def run_tool(name, args, shown):
    """Returns (result for the model, cards to show on screen)."""
    args = args or {}
    if name == 'search_problems':
        hits = kb.search(args.get('query', ''), k=int(args.get('k') or 5), source=args.get('source'))
        return {'results': [kb.summary(d) for d in hits]}, []
    if name == 'get_problem':
        d = kb.get(args.get('id', ''))
        if not d:
            hits = kb.search(args.get('id', ''), k=1)
            d = hits[0] if hits else None
        if not d:
            return {'error': 'No problem with that id. Use search_problems first.'}, []
        return {'problem': kb.summary(d, with_code=bool(args.get('include_code', True)))}, [kb.card(d)]
    if name == 'show_on_screen':
        d = kb.get(args.get('id', ''))
        if not d:
            return {'error': 'unknown id'}, []
        return {'shown': d['id'], 'section': args.get('section', 'all')}, [kb.card(d) | {'focus': args.get('section', 'all')}]
    if name == 'get_playbook':
        secs = kb.playbook_search(args.get('topic', ''), k=3)
        cards = [{'id': 'Playbook', 'title': x['title'], 'source': 'Exam playbook', 'statement': x['text']} for x in secs[:1]]
        return {'sections': [{'title': x['title'], 'text': x['text'][:3500]} for x in secs]}, cards
    return {'error': f'unknown tool {name}'}, []


def interview_tool(name, args, recorder):
    if not recorder:
        return {'error': 'not in an interview'}, []
    if name == 'show_question':
        ids = {q['id'] for q in recorder.rec['questions']}
        d = kb.get(args.get('id', ''))
        if not d or d['id'] not in ids:
            return {'error': f'Use one of the planned ids: {sorted(ids)}'}, []
        return {'shown': d['id']}, [interviews.public_question(d)]
    if name == 'next_question':
        recorder.flush(force_save=True)
        return interviews.next_question(recorder.rec)
    if name == 'record_hint':
        recorder.hint(args)
        return {'recorded': True, 'hints_so_far': recorder.rec['hints']}, []
    if name == 'end_interview':
        recorder.flush(force_save=True)
        recorder.rec['ended'] = time.time()
        interviews.save(recorder.rec)
        return {'ok': True, 'note': 'Say a one-line goodbye. The report is being prepared.'}, []
    return {'error': 'unknown'}, []


# ---------------------------------------------------------------- live session

_clients = {}


def use_vertex():
    return os.environ.get('USE_VERTEX') == '1' or not os.environ.get('GEMINI_API_KEY')


def make_client(location=None):
    from google import genai
    if use_vertex():
        loc = location or LOCATION
        if loc not in _clients:
            _clients[loc] = genai.Client(vertexai=True, project=os.environ.get('GOOGLE_CLOUD_PROJECT'), location=loc)
        return _clients[loc]
    if 'api' not in _clients:
        # the Live endpoint only exists under v1beta/v1alpha for API keys (v1 returns 404)
        from google.genai import types
        _clients['api'] = genai.Client(api_key=os.environ['GEMINI_API_KEY'],
                                       http_options=types.HttpOptions(api_version=os.environ.get('GEMINI_API_VERSION', 'v1beta')))
    return _clients['api']


NEON_SYSTEM = """You are a world-class competitive programmer helping a student prepare for the Infosys SP/DSE
coding test. Answer in this order, briefly: 1) Pattern and the cue in the statement that gives it away.
2) Key idea and why it is correct (counterexample for the obvious wrong approach if there is one).
3) Steps. 4) Time and space complexity against the constraints. 5) Edge cases that break test cases.
6) Clean, tested-style C++17 (bits/stdc++.h, long long, fast IO) in one code block.
If the student sent their own code, find the bugs first, explain each one, then give the fixed code.
The related problems from the student's database are given as context; reuse their notes where they fit
and say which problem id is closest. Do not pad. Plain text plus one C++ code block."""


async def ask_neon(question, code=None, problem_id=None):
    from google.genai import types
    ctx = []
    if problem_id and kb.get(problem_id):
        ctx.append(kb.summary(kb.get(problem_id), with_code=True))
    pid = kb.get(problem_id)['id'] if problem_id and kb.get(problem_id) else None
    for d in kb.search(question, k=3):
        if d['id'] != pid:
            ctx.append(kb.summary(d))
    prompt = f"Question from the student:\n{question}\n"
    if code:
        prompt += f"\nStudent's code:\n```cpp\n{code}\n```\n"
    prompt += "\nRelated problems from the database (JSON):\n" + json.dumps(ctx[:4], ensure_ascii=False)[:20000]
    cfg = types.GenerateContentConfig(system_instruction=NEON_SYSTEM,
                                      thinking_config=types.ThinkingConfig(thinking_level=NEON_THINKING))
    try:
        r = await make_client(NEON_LOCATION).aio.models.generate_content(model=NEON, contents=prompt, config=cfg)
    except Exception as e:
        if 'thinking' in str(e).lower():  # model doesn't take a thinking level: retry plain
            r = await make_client(NEON_LOCATION).aio.models.generate_content(
                model=NEON, contents=prompt, config=types.GenerateContentConfig(system_instruction=NEON_SYSTEM))
        else:
            raise
    return r.text or ''


def live_config(model, mode, speed, handle, lang='en', interview=None):
    from google.genai import types
    vad = None
    if interview:
        tools = [dict(t) for t in interviews.tools_for(interview)]
        if interviews.kind_of(interview) == 'dsa':
            tools += [dict(t) for t in TOOLS if t['name'] == 'ask_neon']
        # Turn-taking: candidates pause to think, so wait longer before treating silence as the end of an answer
        vad = types.RealtimeInputConfig(automatic_activity_detection=types.AutomaticActivityDetection(
            end_of_speech_sensitivity=types.EndSensitivity.END_SENSITIVITY_LOW,
            silence_duration_ms=int(os.environ.get('INTERVIEW_SILENCE_MS', '1500'))))
        instruction = interviews.interviewer_prompt(interview, kb) + ('\n' + LANGS[lang] if LANGS.get(lang) else '')
    else:
        tools = [dict(t) for t in TOOLS]
        instruction = system_prompt(mode, speed, kb, lang)
    for t in tools:
        if t['name'] == 'ask_neon':
            t['behavior'] = 'NON_BLOCKING'  # keep talking while Neon thinks
    return types.LiveConnectConfig(
        response_modalities=['AUDIO'],
        system_instruction=instruction,
        tools=[{'function_declarations': tools}],
        realtime_input_config=vad,
        speech_config=types.SpeechConfig(voice_config=types.VoiceConfig(
            prebuilt_voice_config=types.PrebuiltVoiceConfig(voice_name=VOICE))),
        input_audio_transcription=types.AudioTranscriptionConfig(),
        output_audio_transcription=types.AudioTranscriptionConfig(),
        context_window_compression=types.ContextWindowCompressionConfig(sliding_window=types.SlidingWindow()),
        thinking_config=types.ThinkingConfig(thinking_level='medium') if 'extended-thinking' in model else None,
        session_resumption=types.SessionResumptionConfig(handle=handle) if handle is not None else types.SessionResumptionConfig(),
    )


@app.websocket('/ws')
async def ws_endpoint(ws: WebSocket):
    await ws.accept()
    try:
        start = json.loads(await ws.receive_text())
    except Exception:
        await ws.close(code=1003)
        return
    if not check(start.get('passcode')):
        await ws.send_json({'type': 'error', 'text': 'Wrong passcode.'})
        await ws.close(code=4001)
        return
    mode = start.get('mode', 'coach')
    speed = start.get('speed', '1')
    handle = start.get('resume') or None
    focus = start.get('focus')
    model = start.get('model') if start.get('model') in MODELS else MODEL
    lang = start.get('lang') if start.get('lang') in ('en', 'te', 'te-en') else 'en'
    interview = None
    if start.get('interview'):
        try:
            interview = interviews.load(start['interview'])
        except KeyError:
            await ws.send_json({'type': 'error', 'text': 'Interview not found.', 'fatal': True})
            await ws.close(code=4004)
            return
        if interview['status'] == 'done':
            await ws.send_json({'type': 'error', 'text': 'This interview is already finished.', 'fatal': True})
            await ws.close(code=4004)
            return
        mode, lang = 'interview', interview['setup'].get('lang', lang)
    recorder = interviews.Recorder(interview) if interview else None
    log.info('session start mode=%s speed=%s lang=%s resume=%s', mode, speed, lang, bool(handle))
    if MOCK:
        from mock_live import run_mock
        try:
            await run_mock(ws, run_tool, focus, recorder=recorder, kb=kb, interview_tool=interview_tool)
        finally:
            if recorder:
                recorder.flush(force_save=True)
        return
    try:
        client = make_client(LOCATION)
        async with client.aio.live.connect(model=model, config=live_config(model, mode, speed, handle, lang, interview)) as session:
            await ws.send_json({'type': 'ready', 'model': model, 'neon': NEON, 'interview': bool(interview)})
            if interview and not handle:
                await session.send_realtime_input(text='(The candidate has joined the call. Start the interview.)')
            elif focus and kb.get(focus) and not handle:
                d = kb.get(focus)
                await ws.send_json({'type': 'cards', 'items': [kb.card(d)]})
                await session.send_realtime_input(text=f'(I have problem {d["id"]} "{d.get("title", "")}" open on my screen. '
                                                       f'Call get_problem for it, then start coaching me on it.)')
            await pump(ws, session, model, recorder)
    except WebSocketDisconnect:
        pass
    except Exception as e:  # show the real reason (wrong model id, region, permission) to the user
        if '1011' in str(e) or 'pre-admission' in str(e):
            # Gemini dropped the session while it was still starting up: let the page reconnect by itself
            log.warning('live session closed by Gemini during start-up: %s', e)
            try:
                await ws.send_json({'type': 'retry', 'text': 'Gemini was slow to start the session. Reconnecting…'})
                await ws.close(code=4011)
            except Exception:
                pass
            return
        log.exception('live session failed')
        try:
            await ws.send_json({'type': 'error', 'text': f'{type(e).__name__}: {e}'[:600], 'fatal': True})
            await ws.close(code=4002)
        except Exception:
            pass
    finally:
        if recorder:
            recorder.flush(force_save=True)


async def pump(ws, session, model, recorder=None):
    from google.genai import types
    shown, bg = set(), set()
    send_lock = asyncio.Lock()

    async def handle_tool(fc):
        args = dict(fc.args or {})
        t0 = time.time()
        await ws.send_json({'type': 'tool', 'name': fc.name, 'args': {k: v for k, v in args.items() if k != 'code'}})
        try:
            if fc.name == 'ask_neon':
                if not args.get('code') and last_code['text']:
                    args['code'] = last_code['text']
                text = await ask_neon(args.get('question', ''), args.get('code'), args.get('problem_id'))
                await ws.send_json({'type': 'neon', 'question': args.get('question', ''), 'text': text})
                result, cards = {'answer': text[:12000]}, []
            elif fc.name in ('show_question', 'record_hint', 'end_interview', 'next_question'):
                result, cards = interview_tool(fc.name, args, recorder)
                if fc.name == 'end_interview':
                    await ws.send_json({'type': 'interview_over', 'reason': args.get('reason', '')})
            else:
                result, cards = run_tool(fc.name, args, shown)
        except Exception as e:
            log.exception('tool failed')
            result, cards = {'error': f'{type(e).__name__}: {e}'[:400]}, []
            if fc.name == 'ask_neon':
                await ws.send_json({'type': 'error', 'text': f'Neon call failed: {e}'[:400]})
        log.info('tool %s %.0fms', fc.name, (time.time() - t0) * 1000)
        if cards:
            await ws.send_json({'type': 'cards', 'items': cards})
        resp = types.FunctionResponse(id=fc.id, name=fc.name, response=result)
        if fc.name == 'ask_neon' and 'extended-thinking' not in model:  # extended thinking rejects scheduling
            resp.scheduling = types.FunctionResponseScheduling.WHEN_IDLE
        async with send_lock:
            await session.send_tool_response(function_responses=[resp])

    last_code = {'text': ''}

    # Gemini rejects a session that gets too much audio before its first reply ("pre-admission audio"),
    # so in an interview, where Gemini speaks first, mic audio is dropped until that first reply (10 s at most).
    admitted = asyncio.Event()
    if not recorder:
        admitted.set()
    asyncio.get_running_loop().call_later(10, admitted.set)

    async def upstream():
        while True:
            msg = await ws.receive()
            if msg.get('type') == 'websocket.disconnect':
                raise WebSocketDisconnect()
            if msg.get('bytes') and not admitted.is_set():
                continue
            if msg.get('bytes'):
                await session.send_realtime_input(audio=types.Blob(data=msg['bytes'], mime_type='audio/pcm;rate=16000'))
            elif msg.get('text'):
                m = json.loads(msg['text'])
                if m.get('type') == 'text' and m.get('text'):
                    if recorder and not m['text'].startswith('(Time note'):
                        recorder.add('you', m['text'])
                        recorder.flush()
                    await session.send_realtime_input(text=m['text'])
                elif m.get('type') == 'code' and m.get('text') and recorder:
                    last_code['text'] = m['text'][:20000]
                    recorder.code(m['text'], m.get('note') or '')
                    await session.send_realtime_input(text='(The candidate sent this C++ code for the current question. '
                                                           'Read it and continue the interview.)\n' + m['text'][:20000])
                elif m.get('type') == 'code' and m.get('text'):
                    last_code['text'] = m['text'][:20000]
                    await session.send_realtime_input(text='(I pasted my C++ code. Call ask_neon to review it for bugs and '
                                                           'explain what is wrong and how to fix it. My note: '
                                                           + (m.get('note') or 'please review') + ')')
                elif m.get('type') == 'focus' and kb.get(m.get('id', '')):
                    d = kb.get(m['id'])
                    await session.send_realtime_input(text=f'(I just opened problem {d["id"]} "{d.get("title", "")}" on my screen. '
                                                           f'Call get_problem for it and coach me on it.)')
                elif m.get('type') == 'nudge' and recorder:
                    # buttons on the interview screen, so the candidate is never stuck waiting
                    if m.get('what') == 'next':
                        await session.send_realtime_input(text='(The candidate pressed Next question.)')
                    else:
                        await session.send_realtime_input(audio_stream_end=True)
                        await session.send_realtime_input(text='(The candidate finished answering.)')
                elif m.get('type') == 'audio_end':
                    await session.send_realtime_input(audio_stream_end=True)

    async def downstream():
        while True:
            async for r in session.receive():
                admitted.set()
                if r.session_resumption_update and r.session_resumption_update.resumable and r.session_resumption_update.new_handle:
                    await ws.send_json({'type': 'resume_handle', 'handle': r.session_resumption_update.new_handle})
                if r.go_away:
                    await ws.send_json({'type': 'go_away'})
                if r.tool_call:
                    for fc in r.tool_call.function_calls or []:
                        task = asyncio.create_task(handle_tool(fc))
                        bg.add(task)
                        task.add_done_callback(bg.discard)
                sc = r.server_content
                if not sc:
                    continue
                if sc.interrupted:
                    await ws.send_json({'type': 'interrupted'})
                if sc.input_transcription and sc.input_transcription.text:
                    await ws.send_json({'type': 'transcript', 'who': 'you', 'text': sc.input_transcription.text})
                    if recorder:
                        recorder.add('you', sc.input_transcription.text)
                if sc.output_transcription and sc.output_transcription.text:
                    await ws.send_json({'type': 'transcript', 'who': 'coach', 'text': sc.output_transcription.text})
                    if recorder:
                        recorder.add('coach', sc.output_transcription.text)
                if sc.model_turn:
                    for part in sc.model_turn.parts or []:
                        if part.inline_data and part.inline_data.data:
                            await ws.send_bytes(part.inline_data.data)
                if sc.turn_complete:
                    await ws.send_json({'type': 'turn_complete'})
                    if recorder:
                        recorder.flush()

    tasks = [asyncio.create_task(upstream()), asyncio.create_task(downstream())]
    done, pending = await asyncio.wait(tasks, return_when=asyncio.FIRST_EXCEPTION)
    for t in pending:
        t.cancel()
    for t in done:
        if t.exception() and not isinstance(t.exception(), WebSocketDisconnect):
            raise t.exception()
