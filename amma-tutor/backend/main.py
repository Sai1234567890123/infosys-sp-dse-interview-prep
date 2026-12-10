"""Amma tutor backend: the phone sends her words (already turned into text by the phone's own
Google Telugu speech), we ask a cheap Gemini text model, and send back a Telugu reply plus an
optional screen action. The phone speaks the reply with its own Telugu voice.

Settings (environment variables):
  GOOGLE_CLOUD_PROJECT  use Vertex AI with Cloud Run's service account (tried first; this is what
                    works in sai's project, same as the voice coach)
  VERTEX_LOCATION   Vertex region (default global)
  GEMINI_API_KEY    Gemini Developer API key, tried if Vertex fails
  APP_PASSCODE      passcode the phone sends; nobody else can spend your credits
  MODEL             default gemini-3.5-flash-lite (cheap; about $0.30 in / $2.50 out per 1M tokens).
                    If it fails, FALLBACK_MODELS are tried and the first route that works is kept.
  DAILY_LIMIT       max replies per day before refusing, protects the credits (default 400)
  MOCK=1            fake replies, for testing without a key
"""
import base64, datetime, hmac, json, logging, os, threading, time

from fastapi import FastAPI, Header, HTTPException
from pydantic import BaseModel

from prompts import SYSTEM, build_prompt

log = logging.getLogger('amma')
logging.basicConfig(level=logging.INFO, format='%(asctime)s %(levelname)s %(message)s')

PASSCODE = os.environ.get('APP_PASSCODE', '')
MODEL = os.environ.get('MODEL', 'gemini-3.5-flash-lite')
FALLBACKS = [m.strip() for m in os.environ.get(
    'FALLBACK_MODELS', 'gemini-3.1-flash-lite,gemini-2.5-flash-lite,gemini-3.8-flash').split(',') if m.strip()]
DAILY_LIMIT = int(os.environ.get('DAILY_LIMIT', '400'))
MOCK = os.environ.get('MOCK') == '1'

app = FastAPI(title='Amma tutor')


@app.on_event('startup')
def _warm():
    # build the Gemini client while the container starts, not on her first question
    try:
        if not os.environ.get('MOCK'):
            client(routes()[0])
    except Exception as e:  # never block startup
        logging.getLogger('amma').warning('warm-up skipped: %s', e)
IST = datetime.timezone(datetime.timedelta(hours=5, minutes=30))
MAX_STEPS = int(os.environ.get('MAX_STEPS', '25'))
import re
DANGER = re.compile(r'\b(send|call|video call|voice call|pay|buy|order|place order|checkout|proceed to pay|delete|'
                    r'block|install|share|forward|remove|uninstall)\b|'
                    r'పంపు|పంపండి|కాల్ చేయ|కొను|కొనండి|ఆర్డర్|చెల్లించు|తొలగించు', re.I)
_clients = {}
_working = None          # (route, model) that last worked
_no_think = set()        # (route, model) combos that refused a thinking setting
THINKING = os.environ.get('THINKING', 'on')   # 'off' = never send a thinking setting
_last_error = ''
_count = {'day': '', 'n': 0}
_lock = threading.Lock()


class Turn(BaseModel):
    role: str
    text: str


class ChatIn(BaseModel):
    text: str
    history: list[Turn] = []
    screen: list[str] = []
    app: str = ''
    lesson: str = ''
    progress: str = ''
    mode: str = 'telugu'
    image: str = ''        # base64 JPEG from her camera (guided vision)
    audio: str = ''        # base64 WAV of her voice (cloud voice mode: Gemini hears her directly)
    dialect: str = 'standard'
    family: list[str] = [] # names of family members she can call, e.g. ["అబ్బాయి", "అమ్మాయి"]
    goal: str = ''         # task mode: what she asked the helper to do
    step: int = 0


def routes():
    """Ways to reach Gemini, best first: Vertex AI (service account), then the API key."""
    r = []
    if os.environ.get('GOOGLE_CLOUD_PROJECT'):
        r.append('vertex')
    if os.environ.get('GEMINI_API_KEY'):
        r.append('apikey')
    return r


def client(route):
    if route not in _clients:
        from google import genai
        if route == 'vertex':
            _clients[route] = genai.Client(vertexai=True, project=os.environ['GOOGLE_CLOUD_PROJECT'],
                                           location=os.environ.get('VERTEX_LOCATION', 'global'))
        else:
            _clients[route] = genai.Client(api_key=os.environ['GEMINI_API_KEY'])
    return _clients[route]


async def generate(prompt, image=None, audio=None, level='MINIMAL'):
    """Try the route+model that worked last, then every other combination. Returns (text, route, model)."""
    global _working, _last_error
    from google.genai import types
    def cfg_for(model, think=True):
        kw = dict(system_instruction=SYSTEM, temperature=0.6, max_output_tokens=400,
                  response_mime_type='application/json')
        # speed: little or no "thinking". Gemini 3.x takes a level, 2.5 takes a token budget.
        if think and THINKING != 'off':
            if model.startswith('gemini-2.5'):
                kw['thinking_config'] = types.ThinkingConfig(thinking_budget=0 if level == 'MINIMAL' else 512)
            else:
                kw['thinking_config'] = types.ThinkingConfig(thinking_level=level)
        return types.GenerateContentConfig(**kw)
    combos = [(r, m) for m in [MODEL] + FALLBACKS for r in routes()]
    if _working in combos:
        combos.remove(_working); combos.insert(0, _working)
    errors = []
    dead = set()   # routes that failed on auth, no point trying other models on them
    for route, model in combos:
        if route in dead:
            continue
        try:
            parts = []
            if image:
                parts.append(types.Part.from_bytes(data=image, mime_type='image/jpeg'))
            if audio:
                parts.append(types.Part.from_bytes(data=audio, mime_type='audio/wav'))
            contents = parts + [prompt] if parts else prompt
            try:
                r = await client(route).aio.models.generate_content(model=model, contents=contents,
                                                                    config=cfg_for(model, (route, model) not in _no_think))
            except Exception as e:
                if 'thinking' not in str(e).lower() or (route, model) in _no_think:
                    raise
                _no_think.add((route, model))   # this model doesn't take a thinking setting: retry without
                r = await client(route).aio.models.generate_content(model=model, contents=contents,
                                                                    config=cfg_for(model, False))
            if _working != (route, model):
                log.info('using %s via %s', model, route)
            _working = (route, model)
            return r.text or '{}', route, model
        except Exception as e:
            msg = f'{model} via {route}: {type(e).__name__}: {str(e)[:300]}'
            log.warning('model error %s', msg)
            errors.append(msg)
            if any(k in msg for k in ('API_KEY', 'PERMISSION_DENIED', 'UNAUTHENTICATED', 'DefaultCredentialsError')):
                dead.add(route)
    _last_error = ' | '.join(errors) or 'no route: set GOOGLE_CLOUD_PROJECT or GEMINI_API_KEY'
    raise RuntimeError(_last_error)


def allowed(code):
    if MOCK:
        return True
    return bool(PASSCODE) and hmac.compare_digest((code or '').encode(), PASSCODE.encode())


def count_ok():
    today = datetime.date.today().isoformat()
    with _lock:
        if _count['day'] != today:
            _count.update(day=today, n=0)
        _count['n'] += 1
        return _count['n'] <= DAILY_LIMIT


@app.get('/health')
def health():
    return {'ok': True, 'model': MODEL, 'routes': routes(), 'working': list(_working) if _working else None,
            'mock': MOCK, 'used_today': _count['n'], 'limit': DAILY_LIMIT}


def mock_reply(body):
    """Scripted replies for the emulator test (MOCK=1): exercises task mode with no Gemini."""
    def r(say, typ='none', val='', cont=False):
        return {'say': say, 'action': {'type': typ, 'value': val}, 'continue': cont and body.step < MAX_STEPS,
                'heard': body.text, 'lesson_done': False, 'model': 'mock', 'route': 'mock', 'ms': 1}
    if body.goal:   # task: open Settings, tap Display (or the first safe item), then stop
        if body.step <= 2:   # the phone sends step 2 first (step 1 was opening the app)
            want = next((x for x in body.screen if 'display' in x.lower()), None) or \
                   next((x for x in body.screen if x and not x.startswith('[') and not DANGER.search(x)), '')
            return r('డిస్ప్లే నొక్కుతున్నాను.', 'tap', want, True)
        return r('అయిపోయింది అమ్మా. ఇదే డిస్ప్లే సెట్టింగ్.', 'none', '', False)
    t = body.text.lower()
    if 'settings' in t or 'సెట్టింగ్' in t:
        return r('సరే అమ్మా, సెట్టింగ్స్ తెరుస్తున్నాను.', 'open_app', 'settings', True)
    return r(f'అమ్మా, మీరు అన్నది: {body.text}. బాగుంది!' + (' (ఫోటో వచ్చింది)' if body.image else ''))


@app.post('/chat')
async def chat(body: ChatIn, x_passcode: str = Header(default='')):
    if not allowed(x_passcode):
        raise HTTPException(401, 'wrong passcode')
    if not count_ok():
        return {'say': 'అమ్మా, ఈ రోజుకి సరిపోయింది. రేపు మళ్ళీ మాట్లాడుకుందాం.', 'action': {'type': 'none', 'value': ''},
                'lesson_done': False}
    if MOCK:
        return mock_reply(body)
    audio = None
    if body.audio:
        try:
            audio = base64.b64decode(body.audio)
        except ValueError:
            raise HTTPException(400, 'bad audio')
        if len(audio) > 3_000_000:
            raise HTTPException(413, 'audio too long')
    image = None
    if body.image:
        try:
            image = base64.b64decode(body.image)
        except ValueError:
            raise HTTPException(400, 'bad image')
        if len(image) > 4_000_000:
            raise HTTPException(413, 'photo too big')
    prompt = build_prompt(body.text, [t.model_dump() for t in body.history], body.screen, body.app,
                          body.lesson, body.progress, body.mode, body.goal, body.step, bool(image),
                          datetime.datetime.now(IST).strftime('%Y-%m-%d %H:%M %A'), bool(audio),
                          body.dialect, body.family)
    t0 = time.monotonic()
    # tasks and photos get a little thinking (better steps); plain chat gets the fastest setting
    level = 'LOW' if (body.goal or image) else 'MINIMAL'
    try:
        text, route, model = await generate(prompt, image, audio, level)
    except Exception as e:  # never crash the phone; it says a gentle message, Settings shows `error`
        return {'say': 'అమ్మా, ఒక్క నిమిషం, ఇంటర్నెట్ సరిగా లేదు. మళ్ళీ చెప్పండి.',
                'action': {'type': 'none', 'value': ''}, 'lesson_done': False, 'error': str(e)[:1500]}
    try:
        out = json.loads(text)
    except ValueError:
        out = {'say': text.strip()[:600]}
    act = out.get('action') or {}
    if not isinstance(act, dict):
        act = {}
    # task mode: she asked the helper to do it, so a safe highlight mid-task becomes a tap
    val = str(act.get('value') or '')
    if body.goal and out.get('continue') and str(act.get('type')) == 'highlight' and val and not DANGER.search(val):
        act = {'type': 'tap', 'value': val}
    # second safety net (the phone checks too): never auto-press send/call/pay/buy/delete
    if str(act.get('type')) == 'tap' and DANGER.search(str(act.get('value') or '')):
        act = {'type': 'highlight', 'value': act.get('value')}
        out['continue'] = False
    return {'say': str(out.get('say') or 'అమ్మా, మళ్ళీ చెప్పండి.'),
            'action': {'type': str(act.get('type') or 'none'), 'value': str(act.get('value') or '')},
            'continue': bool(out.get('continue')) and body.step < MAX_STEPS,
            'heard': str(out.get('heard') or ''),
            'lesson_done': bool(out.get('lesson_done')), 'model': model, 'route': route,
            'ms': int((time.monotonic() - t0) * 1000)}


class TtsIn(BaseModel):
    text: str
    dialect: str = 'standard'
    voice: str = 'female'
    lang: str = 'te-IN'


@app.post('/tts')
async def speak(body: TtsIn, x_passcode: str = Header(default='')):
    """Telugu speech in her chosen dialect (Gemini TTS). The phone falls back to its own voice on error."""
    if not allowed(x_passcode):
        raise HTTPException(401, 'wrong passcode')
    if MOCK:
        return {'mp3': '', 'mock': True}
    import asyncio, tts
    try:
        mp3 = await asyncio.to_thread(tts.synth, body.text[:1500], body.dialect, body.voice, body.lang)
    except Exception as e:
        log.warning('tts error: %s', e)
        raise HTTPException(502, f'tts failed: {type(e).__name__}: {str(e)[:300]}')
    return {'mp3': base64.b64encode(mp3).decode()}
