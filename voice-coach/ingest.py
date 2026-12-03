#!/usr/bin/env python3
"""Build the voice coach's knowledge base from the prep data.

Re-runnable: run it again whenever the question lists grow.

    python ingest.py                         # reads /mnt/project-files/infosys-prep
    python ingest.py --src path/to/infosys-prep --out data/kb.json.gz

Sources (each one is optional, missing files are skipped with a warning):
  website/index.html                embedded data: Infosys 945, CF DP, CF greedy, Kumar K greedy/DP
  2026_questions/web_2026_data.json 2026 papers, worked solutions, pattern cards
  2026_questions/pattern_shortcuts_and_study_plan.md   playbook (split by heading)
  leetcode/web_lc_data.json         LeetCode topic list
  voice_kb_extra/*.jsonl            any new questions, one JSON object per line, same
                                    field names as the output docs below (id, title, ...)
  voice_kb_extra/*.md               any extra playbook / tips notes (split by heading)

Output: one gzipped JSON file {"built", "counts", "docs": [...], "playbook": [...]}.
Each doc: id, src, title, url, rating, difficulty, patterns, topics, brief, statement,
sample, key_idea, steps, complexity, dry_run, cpp, notes, related.
"""
import argparse, gzip, json, re, sys, glob, os, datetime

SRC_LABEL = {
    'inf': 'Infosys question (sheet)',
    'y2026': 'Infosys 2026 paper',
    'cfdp': 'Codeforces DP',
    'cfg': 'Codeforces greedy',
    'kg': 'Kumar K greedy sheet',
    'kdp': 'Kumar K DP sheet',
    'lc': 'LeetCode',
    'worked': 'Worked 2026 solution',
    'extra': 'Extra question',
    'cf': 'Codeforces',
}


def s(v):
    if v is None:
        return ''
    if isinstance(v, (list, tuple)):
        return ', '.join(s(x) for x in v if x)
    return str(v).strip()


def lst(v):
    if not v:
        return []
    if isinstance(v, str):
        return [x.strip() for x in re.split(r'[,;]', v) if x.strip()]
    return [s(x) for x in v if x]


def doc(**kw):
    d = {k: kw.get(k) for k in ('id', 'src', 'title', 'url', 'rating', 'difficulty')}
    d['patterns'] = lst(kw.get('patterns'))
    d['topics'] = lst(kw.get('topics'))
    for k in ('brief', 'statement', 'sample', 'key_idea', 'steps', 'complexity',
              'dry_run', 'cpp', 'notes', 'related'):
        d[k] = s(kw.get(k))
    if d['cpp'].strip().lower() in ('see solve.cpp', 'none', 'n/a'):
        d['cpp'] = ''
    d['rating'] = kw.get('rating') or None
    if kw.get('tests'):  # list of {"input": ..., "output": ...}; keep the first few small ones
        d['tests'] = [t for t in kw['tests'] if len(json.dumps(t)) < 2000][:5]
    return {k: v for k, v in d.items() if v not in (None, '', [])}


def warn(msg):
    print('warning:', msg, file=sys.stderr)


def load_site(path):
    try:
        h = open(path, encoding='utf-8').read()
    except OSError:
        warn(f'{path} not found, skipping Infosys/CF/Kumar K sets')
        return {}
    m = re.search(r'<script id="data" type="application/json">(.*?)</script>', h, re.S)
    return json.loads(m.group(1)) if m else {}


def from_site(d):
    out = []
    for q in d.get('inf', []):
        out.append(doc(id=q['id'], src='inf', title=q.get('title'), rating=q.get('cf_rating'),
                       patterns=q.get('patterns'), topics=[q.get('primary_topic')],
                       brief=q.get('brief'), statement=q.get('statement'),
                       sample=' '.join(filter(None, [s(q.get('constraints')), s(q.get('sample'))])),
                       key_idea=q.get('key_idea'), steps=q.get('solution'),
                       complexity=q.get('complexity'), dry_run=q.get('dry_run'), cpp=q.get('cpp'),
                       notes=' '.join(filter(None, [
                           f"Seen: {s(q.get('years'))} {s(q.get('round'))}".strip(),
                           f"Prediction index {q.get('prediction_index')}%" if q.get('prediction_index') else '',
                           s(q.get('notes'))]))))
    for key, src in (('cf', 'cfdp'), ('greedy', 'cfg')):
        for q in d.get(key, []):
            out.append(doc(id='CF ' + q['cf_id'], src=src, title=q.get('name'), url=q.get('url'),
                           rating=q.get('rating'), patterns=q.get('patterns'), topics=q.get('tags'),
                           brief=q.get('brief'), key_idea=q.get('key_idea'), steps=q.get('solution'),
                           complexity=q.get('complexity'), dry_run=q.get('dry_run'), cpp=q.get('cpp'),
                           related=f"Nearest Infosys question: {s(q.get('nearest_infosys_question'))} "
                                   f"(match {q.get('match_pct')}%, prediction {q.get('prediction_index')}%)"))
    for key, src, pre in (('kgreedy', 'kg', 'KG '), ('kdp', 'kdp', 'KDP ')):
        for q in d.get(key, []):
            code = q.get('code') if q.get('code_lang', 'cpp') in ('cpp', 'c++', None) else ''
            out.append(doc(id=pre + q['sheet_id'], src=src, title=q.get('brief', '')[:80],
                           rating=q.get('rating'), patterns=(q.get('patterns') or []) + (q.get('sheet_patterns') or []),
                           topics=q.get('topics'), brief=q.get('brief'),
                           key_idea=q.get('key_idea') or q.get('solution'), steps=q.get('steps'),
                           complexity=q.get('complexity'), dry_run=q.get('dry_run'),
                           cpp=code or q.get('cpp'),
                           related=' '.join(filter(None, [s(q.get('nearest_infosys_question')),
                                                          s(q.get('external_mapping'))]))))
    return out


def from_2026(path):
    try:
        y = json.load(open(path, encoding='utf-8'))
    except OSError:
        warn(f'{path} not found, skipping 2026 papers')
        return [], []
    docs, play = [], []
    worked = {w['key']: w for w in y.get('worked', [])}
    for q in y.get('questions', []):
        w = worked.get(q.get('worked') or '')
        wtxt = ''
        if w:
            wtxt = '\n'.join(f"{b.get('h', '')}: {b.get('t', '')}" for b in w.get('blocks', [])
                             if isinstance(b, dict) and b.get('t'))
        docs.append(doc(id=q['id'], src='y2026', title=q.get('title'), topics=lst(q.get('topic')),
                        patterns=[q.get('family')] if q.get('family') else [],
                        statement=q.get('statement'), sample=q.get('sample'),
                        key_idea=q.get('approach'), steps=wtxt, cpp=q.get('cpp'),
                        notes=f"Asked {q.get('date')} ({q.get('shift')}, {q.get('round')}). "
                              f"Statement clarity: {q.get('clarity')}. {s(q.get('note'))} "
                              f"Tested: {s(q.get('tested')) or 'no'}",
                        related=' '.join(filter(None, [s(q.get('sheets')), s(q.get('lc'))]))[:800]))
    for c in y.get('cards', []):
        ids = ', '.join(f"{i['id']} {i['title']}" for i in c.get('ids', [])[:12])
        play.append({'id': f"card-{c['n']}", 'title': f"Pattern card {c['n']}: {c['name']}",
                     'text': f"When you see: {c.get('cue')}\nDo: {c.get('method')}\nTrap: {c.get('trap')}\n"
                             f"2026 questions with this pattern: {ids}"})
    for key in ('interview_md',):
        if y.get(key):
            play += split_md(y[key], 'interview')
    return docs, play


def from_lc(path):
    try:
        d = json.load(open(path, encoding='utf-8'))
    except OSError:
        warn(f'{path} not found, skipping LeetCode')
        return []
    out = []
    for q in d.get('items', []):
        out.append(doc(id='LC ' + str(q['id']), src='lc', title=q.get('title'), url=q.get('url'),
                       rating=q.get('rating'), difficulty=q.get('difficulty'),
                       patterns=q.get('patterns'), topics=(q.get('topics') or []) + (q.get('lc_tags') or []),
                       brief=q.get('brief'), key_idea=q.get('key_idea'), steps=q.get('steps'),
                       complexity=q.get('complexity'), dry_run=q.get('dry_run'), cpp=q.get('cpp'),
                       notes=s(q.get('note')),
                       related=s(q.get('nearest_infosys_question') or q.get('infosys_link'))))
    return out


def split_md(text, prefix):
    parts, cur, title = [], [], None
    for line in text.splitlines():
        m = re.match(r'^(#{1,3})\s+(.*)', line)
        if m:
            if title and ''.join(cur).strip():
                parts.append((title, '\n'.join(cur).strip()))
            title, cur = m.group(2).strip(), []
        else:
            cur.append(line)
    if title and ''.join(cur).strip():
        parts.append((title, '\n'.join(cur).strip()))
    return [{'id': f'{prefix}-{i}', 'title': t, 'text': x[:6000]} for i, (t, x) in enumerate(parts)]


def exam_playbook(folder):
    """playbook/playbook.md with {{tpl:name}} filled from playbook/templates.cpp."""
    md = os.path.join(folder, 'playbook.md')
    if not os.path.exists(md):
        warn(f'{md} not found, skipping exam playbook')
        return []
    tpl = {}
    tp = os.path.join(folder, 'templates.cpp')
    if os.path.exists(tp):
        for m in re.finditer(r'// == ([\w-]+) ==\n(.*?)// == end ==', open(tp, encoding='utf-8').read(), re.S):
            if m.group(1) != 'name':
                tpl[m.group(1)] = m.group(2).strip()
    text = open(md, encoding='utf-8').read()
    text = re.sub(r'\{\{tpl:([\w-]+)\}\}', lambda m: f"```cpp\n{tpl.get(m.group(1), '')}\n```", text)
    text = re.sub(r'\{\{count:[^}]*\}\}', '', text)
    return split_md(text, 'exam')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--src', default='/mnt/project-files/infosys-prep')
    ap.add_argument('--out', default=os.path.join(os.path.dirname(os.path.abspath(__file__)), 'data', 'kb.json.gz'))
    ap.add_argument('--base', help='start from an existing kb.json.gz instead of --src '
                                   '(for Cloud Shell, where the source folder is not available)')
    ap.add_argument('--extra-dir', action='append', default=[],
                    help='more folders of *.jsonl / *.md to add (e.g. the problem-db export)')
    a = ap.parse_args()
    src = a.src
    extra_dirs = [os.path.join(src, 'voice_kb_extra')] + a.extra_dir
    if a.base:
        with gzip.open(a.base, 'rt', encoding='utf-8') as f:
            base = json.load(f)
        docs, play = base['docs'], base.get('playbook', [])
        extra_dirs = a.extra_dir
    else:
        docs = from_site(load_site(os.path.join(src, 'website', 'index.html')))
        y_docs, play = from_2026(os.path.join(src, '2026_questions', 'web_2026_data.json'))
        docs += y_docs
        docs += from_lc(os.path.join(src, 'leetcode', 'web_lc_data.json'))
        pb = os.path.join(src, '2026_questions', 'pattern_shortcuts_and_study_plan.md')
        if os.path.exists(pb):
            play += split_md(open(pb, encoding='utf-8').read(), 'playbook')
        play += exam_playbook(os.path.join(src, 'playbook'))
    md_files = sorted(f for d in extra_dirs for f in glob.glob(os.path.join(d, '*.md')))
    jl_files = sorted(f for d in extra_dirs for f in glob.glob(os.path.join(d, '*.jsonl')))
    seen_play = {p['id'] for p in play}
    for f in md_files:
        play += [p for p in split_md(open(f, encoding='utf-8').read(), os.path.basename(f)[:-3]) if p['id'] not in seen_play]
    for f in jl_files:
        for line in open(f, encoding='utf-8'):
            if line.strip():
                q = json.loads(line)
                q.setdefault('src', 'extra')
                docs.append(doc(**q))
    # de-duplicate ids: a CF problem can be in both the DP and greedy lists, so merge
    # (first copy wins for text fields, lists are unioned)
    seen = {}
    for d in docs:
        old = seen.get(d['id'])
        if old is None:
            seen[d['id']] = d
            continue
        for k, v in d.items():
            if isinstance(v, list):
                merged, seen_x = [], set()
                for x in (old.get(k) or []) + v:
                    key = (1, json.dumps(x, sort_keys=True)) if isinstance(x, (dict, list)) else (0, x)
                    if key not in seen_x:
                        seen_x.add(key)
                        merged.append(x)
                old[k] = merged
            elif not old.get(k):
                old[k] = v
        if d['src'] != old['src']:
            old['also'] = d['src']
    docs = list(seen.values())
    counts = {}
    for d in docs:
        counts[d['src']] = counts.get(d['src'], 0) + 1
    out = {'built': datetime.date.today().isoformat(), 'labels': SRC_LABEL, 'counts': counts,
           'docs': docs, 'playbook': play}
    os.makedirs(os.path.dirname(a.out), exist_ok=True)
    with gzip.open(a.out, 'wt', encoding='utf-8') as f:
        json.dump(out, f, ensure_ascii=False, separators=(',', ':'))
    print(f'{len(docs)} problems, {len(play)} playbook sections -> {a.out}')
    print(counts)


if __name__ == '__main__':
    main()
