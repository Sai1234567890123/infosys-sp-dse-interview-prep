"""Mock interviews, following the flow of Harkirat Singh's AI interviewer (code100x/ai-interviewer):

  1. Pre-interview: the candidate fills a short form, the server creates an interview record
     (status "pre") and picks the questions from our database.
  2. Live interview: the voice session gets an interviewer prompt built from that record, and the
     server saves every turn of the conversation (both sides) to the record ("in_progress").
  3. End: the candidate (or the interviewer) ends the call.
  4. Result: a separate model reads the whole transcript and writes a score and feedback ("done").

Records are JSON files in INTERVIEW_DIR (default /tmp/interviews). deploy.sh mounts a Cloud Storage
bucket there, so the history survives restarts.
"""
import asyncio, json, os, random, re, time, uuid
from pathlib import Path

DIR = Path(os.environ.get('INTERVIEW_DIR', '/tmp/interviews'))

TRACKS = {
    'DSE': 'Digital Specialist Engineer (DSE): easier questions, implementation, greedy, prefix sums, basic DP',
    'SP': 'Specialist Programmer (SP): harder questions, DP of every kind, graphs, advanced greedy',
}
LEVELS = {'easy': (0, 1300), 'medium': (1250, 1700), 'hard': (1600, 9999)}
RUBRIC = ['Problem understanding', 'Approach and correctness', 'Complexity analysis',
          'Edge cases and testing', 'Coding (C++)', 'Communication']
_locks = {}


def _path(iid):
    if not re.fullmatch(r'[0-9a-f]{32}', iid or ''):
        raise KeyError('bad id')
    return DIR / f'{iid}.json'


def load(iid):
    p = _path(iid)
    if not p.exists():
        raise KeyError('not found')
    return json.loads(p.read_text(encoding='utf-8'))


def save(rec):
    DIR.mkdir(parents=True, exist_ok=True)
    rec['updated'] = time.time()
    tmp = _path(rec['id']).with_suffix('.tmp')
    tmp.write_text(json.dumps(rec, ensure_ascii=False), encoding='utf-8')
    tmp.replace(_path(rec['id']))


def history(limit=30):
    if not DIR.exists():
        return []
    out = []
    for p in sorted(DIR.glob('*.json'), key=lambda p: p.stat().st_mtime, reverse=True)[:limit]:
        try:
            r = json.loads(p.read_text(encoding='utf-8'))
        except Exception:
            continue
        res = r.get('result') or {}
        out.append({'id': r['id'], 'created': r['created'], 'status': r['status'], 'track': r['setup']['track'],
                    'level': r['setup']['level'], 'questions': [q['title'] for q in r['questions']],
                    'score': res.get('overall_score'), 'verdict': res.get('verdict')})
    return out


# ---------------------------------------------------------------- 1. pre-interview

def _rating(d):
    try:
        return int(str(d.get('rating')).split()[0])
    except (TypeError, ValueError):
        pats = ' '.join(d.get('patterns', []) + d.get('topics', [])).lower()
        return 1700 if ('dp' in pats or 'dynamic' in pats or 'graph' in pats) else 1350


def _matches(d, topics):
    if not topics:
        return True
    hay = ' '.join(d.get('patterns', []) + d.get('topics', []) + [d.get('title', '')]).lower()
    return any(t.lower() in hay for t in topics)


def pick_questions(kb, track, level, topics, n, avoid=()):
    lo, hi = LEVELS.get(level, LEVELS['medium'])
    if track == 'DSE':
        hi = min(hi, 1700)
    pool = [d for d in kb.docs
            if d['src'] in ('y2026', 'inf') and d['id'] not in avoid
            and (d.get('statement') or d.get('brief')) and d.get('key_idea')
            and lo <= _rating(d) <= hi and _matches(d, topics)]
    if len(pool) < n:  # relax the topic filter, then the level
        pool = [d for d in kb.docs if d['src'] in ('y2026', 'inf') and d['id'] not in avoid
                and (d.get('statement') or d.get('brief')) and d.get('key_idea') and _matches(d, topics)] or \
               [d for d in kb.docs if d['src'] in ('y2026', 'inf') and d.get('key_idea')]
    # questions from the 2026 papers are what Infosys actually asked, so weight them up
    weights = [3 if d['src'] == 'y2026' else 1 for d in pool]
    chosen = []
    while pool and len(chosen) < n:
        d = random.choices(pool, weights=weights)[0]
        i = pool.index(d)
        pool.pop(i), weights.pop(i)
        chosen.append(d)
    chosen.sort(key=_rating)  # easier first, like the real paper
    return chosen


def create(kb, setup):
    track = setup.get('track') if setup.get('track') in TRACKS else 'SP'
    level = setup.get('level') if setup.get('level') in LEVELS else 'medium'
    n = max(1, min(3, int(setup.get('questions') or 2)))
    minutes = max(10, min(60, int(setup.get('minutes') or 30)))
    topics = [t.strip() for t in (setup.get('topics') or []) if t and t.strip()][:6]
    about = (setup.get('about') or '').strip()[:2000]
    recent = {q['id'] for h in history(10) for q in _safe_questions(h['id'])}
    qs = pick_questions(kb, track, level, topics, n, avoid=recent)
    rec = {
        'id': uuid.uuid4().hex, 'created': time.time(), 'status': 'pre',
        'setup': {'track': track, 'level': level, 'questions': n, 'minutes': minutes, 'topics': topics,
                  'about': about, 'lang': setup.get('lang', 'en')},
        'questions': [{'id': d['id'], 'title': d.get('title', ''), 'rating': _rating(d)} for d in qs],
        'messages': [], 'code': [], 'hints': 0, 'started': None, 'ended': None, 'result': None,
    }
    save(rec)
    return rec


def _safe_questions(iid):
    try:
        return load(iid)['questions']
    except Exception:
        return []


def public_question(d):
    """What the candidate may see during the interview: the statement, never the solution."""
    return {'id': d['id'], 'title': d.get('title', ''), 'source': 'Interview question',
            'statement': d.get('statement') or d.get('brief', ''),
            'sample': d.get('sample', ''), 'interview': True}


# ---------------------------------------------------------------- 2. live interview

def interviewer_prompt(rec, kb):
    s = rec['setup']
    plan = []
    for i, q in enumerate(rec['questions'], 1):
        d = kb.get(q['id']) or {}
        plan.append(f"""QUESTION {i}: id {d.get('id')} "{d.get('title', '')}" (about rating {q['rating']})
Statement (show it with show_question, then read a short version aloud): {d.get('statement') or d.get('brief', '')}
Samples / constraints: {d.get('sample', '') or 'not recorded; make up a small sample and say so'}
REFERENCE (secret, never read it out or show it): pattern {', '.join(d.get('patterns', []))};
key idea: {d.get('key_idea', '')}; complexity: {d.get('complexity', '')};
steps: {(d.get('steps') or '')[:1200]}""")
    per_q = s['minutes'] // max(1, len(rec['questions']))
    about = f"\nWHAT THE CANDIDATE TOLD YOU ABOUT THEMSELVES:\n{s['about']}\n" if s['about'] else ''
    return f"""MODE: MOCK INTERVIEW. You are a calm, friendly but rigorous Infosys technical interviewer running a
{s['minutes']}-minute mock interview for the {TRACKS[s['track']]} role. Level: {s['level']}.
You are the interviewer, not a tutor: do not teach the solution during the interview.
{about}
FLOW
1. Greet the candidate in one or two sentences, say how the interview will go ({len(rec['questions'])} question(s),
   about {per_q} minutes each), and ask them to introduce themselves in 30 seconds. If they told you about
   themselves above, ask one short question about it.
2. For each question in order: call show_question with its id, give a 2-sentence summary aloud, and ask them to
   restate the problem and ask clarifying questions. Then ask for their approach before any code.
3. Probe like a real interviewer, ONE question at a time: why is it correct? what is the time and space
   complexity against the constraints? which edge cases break it (n = 1, all equal, overflow, empty)? can it be
   faster? If they propose a wrong greedy, give a counterexample and let them fix it.
4. If they are stuck for a while, give a small hint and call record_hint. Never give more than three hints per
   question, and never state the full solution.
5. Ask them to code it in C++ in the code box and press "Send code", or to walk through the code out loud.
   When code arrives, read it, ask about one weakness, and call ask_neon only if you need to check correctness.
6. Keep time. Time notes from the system arrive as text in brackets. When the time for a question is up, wrap
   it up politely and move on.
7. After the last question, ask if they have any questions, thank them, and call end_interview. Do not give a
   score or detailed feedback yourself: a separate reviewer writes the report.
Keep each spoken turn short (under 20 seconds). Do not read the REFERENCE notes aloud.

INTERVIEW PLAN
{chr(10).join(plan)}
"""


INTERVIEW_TOOLS = [
    {'name': 'show_question',
     'description': 'Show an interview question on the candidate\'s screen (statement and samples only).',
     'parameters': {'type': 'OBJECT', 'properties': {'id': {'type': 'STRING'}}, 'required': ['id']}},
    {'name': 'record_hint',
     'description': 'Record that you gave the candidate a hint (used in the final report).',
     'parameters': {'type': 'OBJECT', 'properties': {'question_id': {'type': 'STRING'}, 'hint': {'type': 'STRING'}},
                    'required': ['hint']}},
    {'name': 'end_interview',
     'description': 'End the interview after the last question and the closing remarks.',
     'parameters': {'type': 'OBJECT', 'properties': {'reason': {'type': 'STRING'}}}},
]


class Recorder:
    """Turns the streamed transcripts into whole turns and saves them to the interview record."""

    def __init__(self, rec):
        self.rec, self.who, self.buf, self.last_save = rec, None, '', 0.0
        if rec['status'] == 'pre':
            rec['status'], rec['started'] = 'in_progress', time.time()
            save(rec)

    def add(self, who, text):
        if who != self.who:
            self.flush()
            self.who = who
        self.buf += text

    def flush(self, force_save=False):
        if self.who and self.buf.strip():
            self.rec['messages'].append({'who': 'candidate' if self.who == 'you' else 'interviewer',
                                         'text': self.buf.strip(), 't': round(time.time() - (self.rec['started'] or time.time()))})
        self.who, self.buf = None, ''
        if force_save or time.time() - self.last_save > 5:
            save(self.rec)
            self.last_save = time.time()

    def code(self, text, note=''):
        self.flush()
        self.rec['code'].append({'text': text[:20000], 'note': note[:500], 't': round(time.time() - (self.rec['started'] or time.time()))})
        save(self.rec)

    def hint(self, args):
        self.rec['hints'] += 1
        self.rec.setdefault('hint_log', []).append(args)
        save(self.rec)


# ---------------------------------------------------------------- 4. result

RESULT_SCHEMA = {
    'type': 'OBJECT',
    'properties': {
        'overall_score': {'type': 'INTEGER', 'description': '0 to 10'},
        'verdict': {'type': 'STRING', 'enum': ['Strong hire', 'Hire', 'Borderline', 'Not yet']},
        'summary': {'type': 'STRING'},
        'rubric': {'type': 'ARRAY', 'items': {'type': 'OBJECT', 'properties': {
            'area': {'type': 'STRING'}, 'score': {'type': 'INTEGER'}, 'comment': {'type': 'STRING'}},
            'required': ['area', 'score', 'comment']}},
        'questions': {'type': 'ARRAY', 'items': {'type': 'OBJECT', 'properties': {
            'id': {'type': 'STRING'}, 'outcome': {'type': 'STRING', 'enum': ['solved', 'partly', 'not solved', 'not reached']},
            'comment': {'type': 'STRING'}, 'better_approach': {'type': 'STRING'}},
            'required': ['id', 'outcome', 'comment']}},
        'strengths': {'type': 'ARRAY', 'items': {'type': 'STRING'}},
        'improvements': {'type': 'ARRAY', 'items': {'type': 'STRING'}},
        'practice': {'type': 'ARRAY', 'items': {'type': 'STRING'}, 'description': 'search phrases for patterns to practise'},
    },
    'required': ['overall_score', 'verdict', 'summary', 'rubric', 'questions', 'strengths', 'improvements', 'practice'],
}

RESULT_PROMPT = """You are an expert evaluator for Infosys SP/DSE technical interviews. Read the whole mock
interview below and grade the CANDIDATE (not the interviewer). Be honest and specific: quote or paraphrase what
they actually said. Score each rubric area 0-10: {rubric}. The overall score is 0-10.
If the transcript is very short or the candidate barely spoke, say so and score low; do not invent answers.
Hints given: {hints}. For each question say whether they solved it, what was missing, and the better approach in
one or two sentences (use the reference notes). Improvements must be concrete next steps. For "practice", give 3-5
short search phrases for the patterns they should drill (e.g. "interval dp merge cost", "binary search on answer").

SETUP: {setup}
QUESTIONS WITH REFERENCE NOTES: {questions}
CODE THE CANDIDATE SENT: {code}
TRANSCRIPT (interviewer and candidate turns, t = seconds from start): {transcript}
"""


async def evaluate(rec, kb, client, model, mock=False):
    lock = _locks.setdefault(rec['id'], asyncio.Lock())
    async with lock:
        rec = load(rec['id'])
        if rec['status'] == 'done' and rec.get('result'):
            return rec
        qs = []
        for q in rec['questions']:
            d = kb.get(q['id']) or {}
            qs.append({'id': q['id'], 'title': q['title'], 'statement': d.get('statement') or d.get('brief', ''),
                       'key_idea': d.get('key_idea', ''), 'complexity': d.get('complexity', ''),
                       'patterns': d.get('patterns', [])})
        if mock:
            result = _mock_result(rec)
        else:
            from google.genai import types
            prompt = RESULT_PROMPT.format(rubric=', '.join(RUBRIC), hints=rec['hints'],
                                          setup=json.dumps(rec['setup'], ensure_ascii=False),
                                          questions=json.dumps(qs, ensure_ascii=False)[:12000],
                                          code=json.dumps(rec['code'], ensure_ascii=False)[:20000],
                                          transcript=json.dumps(rec['messages'], ensure_ascii=False)[:60000])
            r = await client.aio.models.generate_content(
                model=model, contents=prompt,
                config=types.GenerateContentConfig(response_mime_type='application/json', response_schema=RESULT_SCHEMA))
            result = json.loads(r.text)
        result['overall_score'] = max(0, min(10, int(result.get('overall_score', 0))))
        # turn the practice phrases into real problems from our database
        seen, practice = {q['id'] for q in rec['questions']}, []
        for phrase in result.get('practice', [])[:5]:
            for d in kb.search(phrase, k=4):
                if d['id'] not in seen:
                    seen.add(d['id'])
                    practice.append({'id': d['id'], 'title': d.get('title', ''), 'why': phrase})
                    break
        result['practice_problems'] = practice
        rec['result'], rec['status'] = result, 'done'
        rec['ended'] = rec['ended'] or time.time()
        save(rec)
        return rec


def _mock_result(rec):
    words = sum(len(m['text'].split()) for m in rec['messages'] if m['who'] == 'candidate')
    score = max(1, min(8, words // 20))
    return {
        'overall_score': score, 'verdict': 'Borderline' if score >= 5 else 'Not yet',
        'summary': f'(Mock reviewer) The candidate spoke about {words} words across {len(rec["messages"])} turns.',
        'rubric': [{'area': a, 'score': score, 'comment': '(mock)'} for a in RUBRIC],
        'questions': [{'id': q['id'], 'outcome': 'partly', 'comment': '(mock)', 'better_approach': ''} for q in rec['questions']],
        'strengths': ['(mock) Took part in the interview'],
        'improvements': ['(mock) State the complexity before coding'],
        'practice': [p for q in rec['questions'] for p in [q['title']]][:3],
    }
