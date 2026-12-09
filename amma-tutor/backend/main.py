"""Amma tutor backend: the phone sends her words (already turned into text by the phone's own
Google Telugu speech), we ask a cheap Gemini text model, and send back a Telugu reply plus an
optional screen action. The phone speaks the reply with its own Telugu voice.

Settings (environment variables):
  GEMINI_API_KEY    Gemini Developer API key (Cloud Run reads it from Secret Manager)
  APP_PASSCODE      passcode the phone sends; nobody else can spend your credits
  MODEL             default gemini-3.5-flash-lite (cheap; about $0.30 in / $2.50 out per 1M tokens)
  DAILY_LIMIT       max replies per day before refusing, protects the credits (default 400)
  MOCK=1            fake replies, for testing without a key
"""
import datetime, hmac, json, logging, os, threading

from fastapi import FastAPI, Header, HTTPException
from pydantic import BaseModel

from prompts import SYSTEM, build_prompt

log = logging.getLogger('amma')
logging.basicConfig(level=logging.INFO, format='%(asctime)s %(levelname)s %(message)s')

PASSCODE = os.environ.get('APP_PASSCODE', '')
MODEL = os.environ.get('MODEL', 'gemini-3.5-flash-lite')
DAILY_LIMIT = int(os.environ.get('DAILY_LIMIT', '400'))
MOCK = os.environ.get('MOCK') == '1'

app = FastAPI(title='Amma tutor')
_client = None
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


def client():
    global _client
    if _client is None:
        from google import genai
        _client = genai.Client(api_key=os.environ['GEMINI_API_KEY'])
    return _client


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
    return {'ok': True, 'model': MODEL, 'mock': MOCK, 'used_today': _count['n'], 'limit': DAILY_LIMIT}


@app.post('/chat')
async def chat(body: ChatIn, x_passcode: str = Header(default='')):
    if not allowed(x_passcode):
        raise HTTPException(401, 'wrong passcode')
    if not count_ok():
        return {'say': 'అమ్మా, ఈ రోజుకి సరిపోయింది. రేపు మళ్ళీ మాట్లాడుకుందాం.', 'action': {'type': 'none', 'value': ''},
                'lesson_done': False}
    if MOCK:
        return {'say': f'అమ్మా, మీరు అన్నది: {body.text}. బాగుంది!', 'action': {'type': 'none', 'value': ''},
                'lesson_done': False}
    from google.genai import types
    prompt = build_prompt(body.text, [t.model_dump() for t in body.history], body.screen, body.app,
                          body.lesson, body.progress, body.mode)
    try:
        r = await client().aio.models.generate_content(
            model=MODEL, contents=prompt,
            config=types.GenerateContentConfig(system_instruction=SYSTEM, temperature=0.6,
                                               max_output_tokens=600,
                                               response_mime_type='application/json'))
        out = json.loads(r.text or '{}')
    except Exception as e:  # never crash the phone; it will say a gentle message
        log.warning('model error: %s', e)
        return {'say': 'అమ్మా, ఒక్క నిమిషం, ఇంటర్నెట్ సరిగా లేదు. మళ్ళీ చెప్పండి.',
                'action': {'type': 'none', 'value': ''}, 'lesson_done': False}
    act = out.get('action') or {}
    if not isinstance(act, dict):
        act = {}
    return {'say': str(out.get('say') or 'అమ్మా, మళ్ళీ చెప్పండి.'),
            'action': {'type': str(act.get('type') or 'none'), 'value': str(act.get('value') or '')},
            'lesson_done': bool(out.get('lesson_done'))}
