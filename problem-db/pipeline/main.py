#!/usr/bin/env python3
"""Problem database pipeline.

  python main.py collect          build OUT/manifest.jsonl (all CF + LC problems, tiered by Infosys relevance)
  python main.py solve            solve + test this task's share of the manifest, one JSON per problem in OUT/results/
  python main.py export           OUT/export/problems.jsonl (BigQuery) + OUT/export/voice_kb_extra/*.jsonl (voice coach)
  python main.py import-existing  add the ~4,300 problems already in the study guide (voice coach kb.json.gz)

Settings come from environment variables (Cloud Run Jobs sets CLOUD_RUN_TASK_INDEX / CLOUD_RUN_TASK_COUNT):
  OUT=gs://bucket/problem-db (or a local folder)   MODEL=gemini-4-neon (or mock)   MAX_USD=total budget for the run
  LIMIT=only the first N manifest items (pilot)    TIERS=A,B,C   THREADS=4   MAX_ATTEMPTS=3   STRESS_RUNS=150
  RETRY_FAILED=1 to retry problems that failed before   SRC=cf,lc
"""
import collections
import datetime
import gzip
import json
import os
import sys
import threading
import traceback
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import store  # noqa: E402

OUT = os.environ.get('OUT', os.path.join(HERE, '..', 'out'))
DONE = ('samples+stress', 'samples', 'stress', 'no_statement', 'premium_no_statement', 'skipped_interactive',
        'already_in_guide')

CF_CORE = {'dp', 'greedy', 'binary search', 'graphs', 'dfs and similar', 'bitmasks', 'two pointers', 'strings',
           'trees', 'number theory', 'shortest paths', 'dsu', 'sortings', 'math', 'combinatorics',
           'constructive algorithms', 'data structures', 'implementation', 'brute force'}


def now():
    return datetime.datetime.now(datetime.timezone.utc).isoformat(timespec='seconds')


def safe(pid):
    return pid.replace(' ', '_').replace('/', '_')


def existing_ids():
    with open(os.path.join(HERE, 'existing_ids.txt')) as f:
        return {l.strip() for l in f if l.strip()}


# ---------------- collect ----------------

def tier(p):
    r = p.get('rating')
    if p['src'] == 'cf':
        if p.get('interactive'):
            return 'C'
        if r and 1200 <= r <= 2200 and CF_CORE & set(p['tags']):
            return 'A'
        if r and 800 <= r <= 2600:
            return 'B'
        return 'C'
    if p.get('paid'):
        return 'P'
    if p.get('difficulty') in ('Medium', 'Hard') and (r is None or r <= 2400):
        return 'A'
    return 'B'


def collect():
    import sources
    want = set(os.environ.get('SRC', 'cf,lc').split(','))
    items = []
    if 'cf' in want:
        cf = sources.cf_list()
        print('codeforces: %d problems' % len(cf))
        items += cf
    if 'lc' in want:
        lc, _ = sources.lc_list()
        print('leetcode: %d problems (%d premium)' % (len(lc), sum(1 for x in lc if x.get('paid'))))
        items += lc
    have = existing_ids()
    for p in items:
        p['tier'] = tier(p)
        p['existing'] = p['id'] in have
    items.sort(key=lambda p: (p['existing'], p['tier'], abs((p.get('rating') or 1800) - 1750),
                              -p.get('solved', 0)))
    store.write_text(store.join(OUT, 'manifest.jsonl'), '\n'.join(json.dumps(p) for p in items) + '\n')
    c = collections.Counter((p['src'], 'existing' if p['existing'] else p['tier']) for p in items)
    print('manifest: %d items' % len(items))
    for k in sorted(c):
        print('  %s %s: %d' % (k[0], k[1], c[k]))


# ---------------- solve ----------------

def split_lc(code):
    if '// ---- driver ----' in code:
        a, b = code.split('// ---- driver ----', 1)
        return a.rstrip() + '\n', b
    return code, ''


def solve_one(item, model, neenza):
    import sources
    from llm import parse_json
    from prompts import SYSTEM, solve_prompt, fix_prompt
    from runner import Tester
    rec = {k: item.get(k) for k in ('id', 'src', 'title', 'url', 'rating', 'difficulty', 'tags', 'tier', 'solved')}
    rec.update(origin='pipeline', model=model.model, updated=now())
    if item.get('existing'):
        return dict(rec, status='already_in_guide')
    if item['src'] == 'cf':
        if item.get('interactive'):
            return dict(rec, status='skipped_interactive')
        st = sources.cf_statement(item['url'])
    else:
        if item.get('paid'):
            return dict(rec, status='premium_no_statement')
        st = sources.lc_statement(item, neenza)
    if not st or not st.get('statement'):
        return dict(rec, status='no_statement' if item['src'] == 'cf' else 'premium_no_statement')
    is_lc = item['src'] == 'lc'
    turns = [('user', solve_prompt(item, st))]
    data, usd, err, saved, samples = {}, 0.0, '', [], []
    attempts = int(os.environ.get('MAX_ATTEMPTS', '3'))
    for attempt in range(1, attempts + 1):
        text, c = model.chat(turns, SYSTEM, item['id'])
        usd += c
        turns.append(('model', text))
        try:
            data.update(parse_json(text))
        except Exception as e:  # noqa: BLE001
            err = 'reply was not valid JSON (%s)' % e
            turns.append(('user', 'Your reply was not valid JSON. Return the full JSON object again.'))
            continue
        samples = data.get('samples') if is_lc else st.get('samples')
        samples = [s for s in (samples or []) if isinstance(s, dict) and 'input' in s and 'output' in s]
        t = Tester({'solution': data.get('solution_cpp', ''), 'brute': data.get('brute_cpp', ''),
                    'gen': data.get('gen_cpp', ''), 'checker': data.get('checker_cpp', '')},
                   int(os.environ.get('STRESS_RUNS', '150')))
        try:
            err = t.build() or t.samples(samples)
            saved = []
            if not err:
                err, saved = t.stress()
        finally:
            t.close()
        if not err:
            stressed = bool(saved)
            status = 'samples+stress' if stressed else 'samples'
            if not samples and stressed:
                status = 'stress'
            break
        turns.append(('user', fix_prompt(err, is_lc)))
    else:
        status = 'failed'
    sol = data.get('solution_cpp', '')
    shown, driver = split_lc(sol) if is_lc else (sol, '')
    rec.update({k: data.get(k) for k in ('brief', 'statement', 'key_idea', 'steps', 'complexity', 'dry_run',
                                         'notes', 'patterns', 'topics', 'brute_cpp', 'gen_cpp', 'checker_cpp')})
    if not rec.get('rating') and isinstance(data.get('rating'), int):
        rec['rating'] = data['rating']
        rec['rating_src'] = 'estimate'
    rec.update(cpp=shown, driver_cpp=driver, tests=samples + saved,
               status=status, tested=status, attempts=attempt, usd=round(usd, 5),
               error='' if status != 'failed' else err[:2000])
    return rec


def solve():
    from llm import Model, BudgetExceeded
    import sources
    idx = int(os.environ.get('CLOUD_RUN_TASK_INDEX', '0'))
    cnt = int(os.environ.get('CLOUD_RUN_TASK_COUNT', '1'))
    max_usd = os.environ.get('MAX_USD')
    model = Model(max_usd=float(max_usd) / cnt if max_usd else None)
    items = store.read_jsonl(store.join(OUT, 'manifest.jsonl'))
    tiers = set(os.environ.get('TIERS', 'A,B,C').split(','))
    srcs = set(os.environ.get('SRC', 'cf,lc').split(','))
    items = [p for p in items if not p['existing'] and p['tier'] in tiers and p['src'] in srcs]
    if os.environ.get('LIMIT'):
        items = items[:int(os.environ['LIMIT'])]
    mine = items[idx::cnt]
    neenza = {}
    if any(p['src'] == 'lc' for p in mine):
        try:
            _, neenza = sources.lc_list()
        except Exception:  # noqa: BLE001
            traceback.print_exc()
    retry = os.environ.get('RETRY_FAILED') == '1'
    stats = collections.Counter()
    lock = threading.Lock()
    stop = threading.Event()

    def work(p):
        if stop.is_set():
            return
        path = store.join(OUT, 'results', p['src'], safe(p['id']) + '.json')
        if store.exists(path):
            old = store.read_json(path)
            if old.get('status') in DONE or (old.get('status') == 'failed' and not retry):
                with lock:
                    stats['skipped_done'] += 1
                return
        try:
            rec = solve_one(p, model, neenza)
        except BudgetExceeded:
            stop.set()
            return
        except Exception as e:  # noqa: BLE001
            traceback.print_exc()
            rec = {'id': p['id'], 'src': p['src'], 'title': p['title'], 'url': p['url'], 'status': 'error',
                   'error': repr(e)[:1000], 'updated': now()}
        store.write_json(path, rec)
        with lock:
            stats[rec['status']] += 1
            n = sum(stats.values())
        if n % 10 == 0:
            print('task %d: %d done, $%.2f spent, %s' % (idx, n, model.spent, dict(stats)), flush=True)

    with ThreadPoolExecutor(int(os.environ.get('THREADS', '4'))) as ex:
        list(ex.map(work, mine))
    summary = {'task': idx, 'of': cnt, 'items': len(mine), 'stats': dict(stats), 'usd': round(model.spent, 4),
               'tokens_in': model.tokens_in, 'tokens_out': model.tokens_out, 'calls': model.calls,
               'budget_hit': stop.is_set(), 'finished': now()}
    store.write_json(store.join(OUT, 'runs', '%s_task%04d.json' % (now().replace(':', ''), idx)), summary)
    print(json.dumps(summary))


# ---------------- export ----------------

KB_FIELDS = ('id', 'src', 'title', 'url', 'rating', 'difficulty', 'patterns', 'topics', 'brief', 'statement',
             'key_idea', 'steps', 'complexity', 'dry_run', 'cpp', 'notes', 'tests')


def export():
    rows = []
    for path in store.list_names(store.join(OUT, 'results')):
        if path.endswith('.json'):
            rows.append(store.read_json(path))
    for path in store.list_names(store.join(OUT, 'existing')):
        if path.endswith('.jsonl'):
            rows += store.read_jsonl(path)
    seen = {}
    for r in rows:  # a pipeline result beats the existing copy only when it is tested
        old = seen.get(r['id'])
        if old is None or (old.get('origin') == 'existing' and r.get('status') in ('samples+stress', 'samples', 'stress')):
            seen[r['id']] = r
    rows = sorted(seen.values(), key=lambda r: (r.get('src', ''), r['id']))
    bq = []
    str_cols = BQ_COLS - {'tags', 'patterns', 'topics', 'rating', 'solved', 'attempts', 'usd', 'tests'}
    for r in rows:
        b = dict(r)
        b['tests'] = json.dumps(r.get('tests') or [])
        for k in ('tags', 'patterns', 'topics'):
            v = b.get(k) or []
            b[k] = [str(x) for x in v] if isinstance(v, list) else [str(v)]
        for k in str_cols:
            v = b.get(k)
            if isinstance(v, list):
                b[k] = '\n'.join(str(x) for x in v if x is not None)
            elif isinstance(v, dict):
                b[k] = json.dumps(v, ensure_ascii=False)
            elif v is not None and not isinstance(v, str):
                b[k] = str(v)
        if b.get('rating') not in (None, ''):
            try:
                b['rating'] = int(float(b['rating']))
            except (TypeError, ValueError):
                b['rating'] = None
        bq.append({k: v for k, v in b.items() if k in BQ_COLS and v not in (None, '')})
    store.write_text(store.join(OUT, 'export', 'problems.jsonl'), '\n'.join(json.dumps(b) for b in bq) + '\n')
    ok = [r for r in rows if r.get('origin') == 'pipeline' and r.get('status') in ('samples+stress', 'samples', 'stress')]
    for i in range(0, len(ok), 1000):
        shard = [json.dumps({k: r[k] for k in KB_FIELDS if r.get(k) not in (None, '', [])}) for r in ok[i:i + 1000]]
        store.write_text(store.join(OUT, 'export', 'voice_kb_extra', 'problemdb_%02d.jsonl' % (i // 1000 + 1)),
                         '\n'.join(shard) + '\n')
    c = collections.Counter((r.get('src'), r.get('status')) for r in rows)
    usd = sum(r.get('usd') or 0 for r in rows)
    print('exported %d rows, %d new tested problems for the voice coach, model cost so far $%.2f' % (len(rows), len(ok), usd))
    for k in sorted(c, key=str):
        print('  %s %s: %d' % (k[0], k[1], c[k]))


BQ_COLS = {'id', 'src', 'title', 'url', 'rating', 'rating_src', 'difficulty', 'tier', 'solved', 'tags', 'patterns',
           'topics', 'brief', 'statement', 'key_idea', 'steps', 'complexity', 'dry_run', 'notes', 'cpp',
           'driver_cpp', 'brute_cpp', 'gen_cpp', 'checker_cpp', 'tests', 'status', 'tested', 'attempts', 'usd',
           'model', 'origin', 'error', 'updated'}


def import_existing(kb_path):
    d = json.load(gzip.open(kb_path))
    out = []
    for x in d['docs']:
        r = dict(x, origin='existing', status='existing_guide', updated=now())
        r['tests'] = x.get('tests') or ([{'input': x['sample'], 'output': ''}] if x.get('sample') else [])
        out.append(json.dumps(r, ensure_ascii=False))
    store.write_text(store.join(OUT, 'existing', 'guide_docs.jsonl'), '\n'.join(out) + '\n')
    print('imported %d existing problems' % len(out))


if __name__ == '__main__':
    cmd = sys.argv[1] if len(sys.argv) > 1 else 'solve'
    if cmd == 'collect':
        collect()
    elif cmd == 'solve':
        solve()
    elif cmd == 'export':
        export()
    elif cmd == 'import-existing':
        import_existing(sys.argv[2] if len(sys.argv) > 2 else os.path.join(HERE, '..', 'data', 'guide_kb.json.gz'))
    else:
        sys.exit(__doc__)
