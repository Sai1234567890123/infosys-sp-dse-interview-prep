"""Resume features, following Harkirat Singh's AI interviewer video (screens: drop resume -> roast / improve / interview).

The uploaded file goes to the object store first (the same private Cloud Storage bucket that keeps the
interviews, under resumes/). The text is pulled out of the PDF here, because Gemini 4 Neon is text-only.
Neon then roasts the resume, suggests improvements the user can accept and export, or plans a tailored
7-8 question interview about the candidate's own experience.
"""
import io, json, re, time, uuid
from pathlib import Path

import interviews

MAX_BYTES = 5 * 1024 * 1024


def _dir():
    return interviews.DIR / 'resumes'


def _path(rid, ext):
    if not re.fullmatch(r'[0-9a-f]{32}', rid or ''):
        raise KeyError('bad id')
    return _dir() / f'{rid}.{ext}'


def load(rid):
    p = _path(rid, 'json')
    if not p.exists():
        raise KeyError('not found')
    return json.loads(p.read_text(encoding='utf-8'))


def save(rec):
    _dir().mkdir(parents=True, exist_ok=True)
    tmp = _path(rec['id'], 'tmp')
    tmp.write_text(json.dumps(rec, ensure_ascii=False), encoding='utf-8')
    tmp.replace(_path(rec['id'], 'json'))


def delete(rid):
    for ext in ('json', 'pdf'):
        p = _path(rid, ext)
        if p.exists():
            p.unlink()


def pdf_text(data):
    from pypdf import PdfReader
    reader = PdfReader(io.BytesIO(data))
    return '\n'.join((page.extract_text() or '') for page in reader.pages[:6])


def create(data, filename, content_type):
    """Store the original file, extract its text and save a resume record."""
    if len(data) > MAX_BYTES:
        raise ValueError('The file is over 5 MB.')
    is_pdf = data[:5] == b'%PDF-'
    if is_pdf:
        try:
            text = pdf_text(data)
        except Exception as e:
            raise ValueError(f'Could not read this PDF ({type(e).__name__}).')
    elif (content_type or '').startswith('text/'):
        text = data.decode('utf-8', 'replace')
    else:
        raise ValueError('Upload a PDF, or paste your resume as text.')
    text = re.sub(r'[ \t]+', ' ', text).strip()
    if len(text) < 80:
        raise ValueError('No text found in this file (is it a scanned image?). Paste the text instead.')
    rid = uuid.uuid4().hex
    _dir().mkdir(parents=True, exist_ok=True)
    if is_pdf:
        _path(rid, 'pdf').write_bytes(data)
    rec = {'id': rid, 'created': time.time(), 'filename': (filename or 'resume')[:120],
           'stored_pdf': is_pdf, 'text': text[:20000], 'roast': None, 'improve': None}
    save(rec)
    return rec


def public(rec):
    return {'id': rec['id'], 'filename': rec['filename'], 'created': rec['created'], 'chars': len(rec['text']),
            'preview': rec['text'][:400], 'roast': rec.get('roast'), 'improve': rec.get('improve')}


# ---------------------------------------------------------------- Neon calls

ROAST_SCHEMA = {
    'type': 'OBJECT',
    'properties': {
        'headline': {'type': 'STRING', 'description': 'one punchy line'},
        'score': {'type': 'INTEGER', 'description': '0 to 10, how it would do with a tech recruiter'},
        'roasts': {'type': 'ARRAY', 'items': {'type': 'OBJECT', 'properties': {
            'line': {'type': 'STRING', 'description': 'the roast, witty but useful'},
            'fix': {'type': 'STRING', 'description': 'what to do instead'}}, 'required': ['line', 'fix']}},
        'good': {'type': 'ARRAY', 'items': {'type': 'STRING'}},
    },
    'required': ['headline', 'score', 'roasts', 'good'],
}

ROAST_PROMPT = """Roast this resume like a sharp, funny senior engineer who reviews hundreds of resumes for
Indian product companies and Infosys SP/DSE roles. Be witty, never cruel about the person, and always useful:
every roast needs a concrete fix. 6 to 9 roasts, most important first: vague bullets, no numbers, buzzword
soup, tutorial projects, missing links (GitHub, LeetCode/Codeforces), formatting, length, weak skills section.
Also list 2-4 things that are genuinely good. Quote the resume's own words where you can.

RESUME TEXT:
{text}
"""

IMPROVE_SCHEMA = {
    'type': 'OBJECT',
    'properties': {
        'resume_markdown': {'type': 'STRING', 'description': 'the ORIGINAL resume, cleaned into Markdown, same content'},
        'suggestions': {'type': 'ARRAY', 'items': {'type': 'OBJECT', 'properties': {
            'section': {'type': 'STRING'},
            'before': {'type': 'STRING', 'description': 'exact text copied from resume_markdown'},
            'after': {'type': 'STRING'},
            'why': {'type': 'STRING'}}, 'required': ['section', 'before', 'after', 'why']}},
        'missing': {'type': 'ARRAY', 'items': {'type': 'STRING'}, 'description': 'things to add that only the user knows'},
    },
    'required': ['resume_markdown', 'suggestions', 'missing'],
}

IMPROVE_PROMPT = """Improve this resume for software engineering roles (Infosys SP/DSE and product companies).
1. resume_markdown: rewrite the ORIGINAL resume as clean Markdown (# name, contact line, ## sections, - bullets)
   WITHOUT changing its content yet.
2. suggestions: 6 to 12 edits. "before" must be copied EXACTLY from resume_markdown (a whole bullet or line) so it
   can be replaced. "after" is the improved line: strong verb, what was built, tech, and a measurable result.
   Never invent numbers or facts: where a number is needed write a placeholder like [X users] or [N%].
3. missing: things the user should add that only they know (e.g. GitHub link, Codeforces rating).

RESUME TEXT:
{text}
"""

PLAN_SCHEMA = {
    'type': 'OBJECT',
    'properties': {
        'candidate_summary': {'type': 'STRING'},
        'questions': {'type': 'ARRAY', 'items': {'type': 'OBJECT', 'properties': {
            'question': {'type': 'STRING', 'description': 'one spoken question, under 35 words'},
            'topic': {'type': 'STRING', 'description': 'project, skill or area from the resume'},
            'follow_ups': {'type': 'ARRAY', 'items': {'type': 'STRING'}},
            'good_answer': {'type': 'STRING', 'description': 'what a strong answer covers (secret)'}},
            'required': ['question', 'topic', 'follow_ups', 'good_answer']}},
    },
    'required': ['candidate_summary', 'questions'],
}

PLAN_PROMPT = """You are preparing a {n}-question technical interview based ONLY on this candidate's resume, for the
{role} role. Like a real AI interview at a data lab: ask about THEIR projects and experience, go deep
(design choices, trade-offs, what broke, how they measured it, what they would change), and check the
fundamentals behind the tech they list (e.g. a REST API project -> HTTP, auth, database indexing).
Order: start easy and personal (walk me through project X), then go deeper. Include one behavioural question
(conflict, deadline or failure) and, if the resume lists DSA / competitive programming, one short DSA question.
Each question is spoken aloud, so keep it short and single-part. Give 1-2 follow-ups and a short note of what a
strong answer covers.
{extra}
RESUME TEXT:
{text}
"""


async def _json_call(client, model, prompt, schema):
    from google.genai import types
    r = await client.aio.models.generate_content(
        model=model, contents=prompt,
        config=types.GenerateContentConfig(response_mime_type='application/json', response_schema=schema))
    return json.loads(r.text)


async def roast(rec, client, model, mock=False):
    if rec.get('roast'):
        return rec['roast']
    res = _mock_roast(rec) if mock else await _json_call(client, model, ROAST_PROMPT.format(text=rec['text']), ROAST_SCHEMA)
    res['score'] = max(0, min(10, int(res.get('score', 0))))
    rec['roast'] = res
    save(rec)
    return res


async def improve(rec, client, model, mock=False):
    if rec.get('improve'):
        return rec['improve']
    res = _mock_improve(rec) if mock else await _json_call(client, model, IMPROVE_PROMPT.format(text=rec['text']), IMPROVE_SCHEMA)
    md = res.get('resume_markdown', '')
    # keep only suggestions whose "before" text really is in the resume, so "accept" can apply them
    res['suggestions'] = [s for s in res.get('suggestions', []) if s.get('before') and s['before'] in md][:12]
    rec['improve'] = res
    save(rec)
    return res


async def plan_interview(rec, n, role, about, client, model, mock=False):
    if mock:
        return _mock_plan(rec, n)
    extra = f'The candidate also says: {about}\n' if about else ''
    res = await _json_call(client, model, PLAN_PROMPT.format(n=n, role=role, extra=extra, text=rec['text']), PLAN_SCHEMA)
    res['questions'] = [q for q in res.get('questions', []) if q.get('question')][:n]
    if not res['questions']:
        raise ValueError('Neon returned no questions')
    return res


# ---------------------------------------------------------------- stand-ins for MOCK_LIVE=1

def _first_lines(rec, k):
    return [l.strip() for l in rec['text'].splitlines() if len(l.strip()) > 25][:k] or [rec['text'][:80]]


def _mock_roast(rec):
    lines = _first_lines(rec, 4)
    return {'headline': '(Mock) A resume that whispers when it should shout.', 'score': 5,
            'roasts': [{'line': f'"{l[:80]}" says what you did, not what changed because of it.',
                        'fix': 'Add the result: users, speed-up, accuracy, money saved.'} for l in lines],
            'good': ['(mock) Clear section order']}


def _mock_improve(rec):
    lines = _first_lines(rec, 3)
    md = '\n'.join('- ' + l for l in _first_lines(rec, 40))
    return {'resume_markdown': md,
            'suggestions': [{'section': 'Experience', 'before': '- ' + l, 'after': '- Built ' + l + ' used by [X users]',
                             'why': '(mock) Lead with impact'} for l in lines],
            'missing': ['(mock) GitHub link']}


def _mock_plan(rec, n):
    lines = _first_lines(rec, n)
    qs = [{'question': f'Walk me through this: {lines[i % len(lines)][:70]}. What was the hardest part?',
           'topic': lines[i % len(lines)][:40], 'follow_ups': ['How did you test it?'],
           'good_answer': '(mock) concrete design choices and numbers'} for i in range(n)]
    return {'candidate_summary': '(mock) candidate summary', 'questions': qs}
