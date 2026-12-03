"""Add the problem-db (cloud) problems to the guide as the "Cloud DB (new)" tab, matched to the Infosys questions.

Usage (from infosys-prep/):
  python3 problem-db-tab/build_cloud_tab.py BASE_HTML OUT_DIR JSONL [JSONL ...]
JSONL = problem-db exports (voice_kb_extra/problemdb_*.jsonl or gs://.../export/voice_kb_extra/*.jsonl copied locally).
Every problem is scored with score_kumar_k.score (same match % / prediction index as the CF, Kumar K and LeetCode tabs).
Writes OUT_DIR/index.html (BASE plus the tab; re-running replaces an earlier copy of the tab) and OUT_DIR/cloud_db.json.
"""
import collections, json, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
_a = sys.argv; sys.argv = [_a[0], os.environ['INFOSYS_DATA_DIR']] if os.environ.get('INFOSYS_DATA_DIR') else [_a[0]]
sys.path.insert(0, os.path.join(HERE, '..', 'scripts'))
import score_kumar_k as S  # noqa: E402
sys.argv = _a

def txt(v):
    if v is None:
        return ''
    if isinstance(v, list):
        return '\n'.join(str(x) for x in v if x is not None)
    if isinstance(v, dict):
        return json.dumps(v, ensure_ascii=False)
    return str(v)

base, out_dir, files = sys.argv[1], sys.argv[2], sys.argv[3:]
seen = {}
for f in files:
    for line in open(f, encoding='utf-8'):
        if line.strip():
            r = json.loads(line)
            seen[r['id']] = r
VALID_P = {p for q in S.inf for p in q['_p']} | {'Binary-search-on-answer', 'DP-optimization', 'Geometry'}
items = []
for r in seen.values():
    pats = [p for p in (r.get('patterns') or []) if isinstance(p, str)]
    topics = [t for t in (r.get('topics') or []) if isinstance(t, str)]
    try:
        rating = int(float(r.get('rating') or 0)) or None
    except (TypeError, ValueError):
        rating = None
    m, near, pred = S.score(set(p for p in pats if p in VALID_P) or set(pats), set(topics), rating or 1500)
    tests = [t for t in (r.get('tests') or []) if len(t.get('input', '')) + len(t.get('output', '')) < 600][:2]
    items.append(dict(id=r['id'], src=r.get('src', ''), title=txt(r.get('title', '')), url=txt(r.get('url', '')), rating=rating,
                      difficulty=txt(r.get('difficulty', '')), patterns=pats, topics=topics, brief=txt(r.get('brief', '')),
                      statement=txt(r.get('statement', '')), key_idea=txt(r.get('key_idea', '')), steps=txt(r.get('steps', '')),
                      complexity=txt(r.get('complexity', '')), dry_run=txt(r.get('dry_run', '')), cpp=txt(r.get('cpp', '')),
                      notes=txt(r.get('notes', '')), tests=tests, match_pct=m, prediction_index=pred,
                      nearest_infosys_question=txt(near)))
items.sort(key=lambda x: (-x['prediction_index'], -x['match_pct']))
tc = collections.Counter(t.strip() for q in S.inf for t in q['all_topics'].split(',') if t.strip())
tc.pop('SQL', None); tc.pop('Other', None)
cc = collections.Counter(t for r in items for t in r['topics'])
topics = [dict(topic=t, infosys=c, n=cc.get(t, 0)) for t, c in tc.most_common()]
src = collections.Counter(r['src'] for r in items)
status = ('%d problems solved and tested in Google Cloud (%d Codeforces, %d LeetCode), every one matched to the '
          'Infosys questions. Sorted by prediction index, highest first.' % (len(items), src['cf'], src['lc']))
os.makedirs(out_dir, exist_ok=True)
# Split the items so no published file is over ~6 MB (the artifact limit is 16 MB per file).
for old in os.listdir(out_dir):
    if re.fullmatch(r'cloud_db(_\d+)?\.json', old):
        os.remove(os.path.join(out_dir, old))
parts, cur, size = [], [], 0
for it in items:
    n = len(json.dumps(it, ensure_ascii=False))
    if cur and size + n > 6_000_000:
        parts.append(cur); cur, size = [], 0
    cur.append(it); size += n
if cur: parts.append(cur)
names = ['cloud_db_%d.json' % (i + 1) for i in range(len(parts))]
for nm, part in zip(names, parts):
    with open(os.path.join(out_dir, nm), 'w', encoding='utf-8') as f:
        json.dump(part, f, ensure_ascii=False, separators=(',', ':'))
with open(os.path.join(out_dir, 'cloud_db.json'), 'w', encoding='utf-8') as f:
    json.dump(dict(parts=names, topics=topics, status=status), f, ensure_ascii=False, separators=(',', ':'))

html = open(base, encoding='utf-8').read()
html = re.sub(r'<style id="cdb-css">.*?</style>\n', '', html, flags=re.S)
html = re.sub(r'  <section id="tab-cdb".*?</section>\n\n', '', html, flags=re.S)
html = re.sub(r'<script id="cdb-js">.*?</script>\n', '', html, flags=re.S)
html = html.replace('\n    <button role="tab" data-tab="cdb" aria-selected="false">Cloud DB (new)</button>', '')
CSS = """<style id="cdb-css">
#cdb-topics{border-collapse:collapse;width:100%;max-width:640px;margin:0 0 14px;font-size:14px}
#cdb-topics th,#cdb-topics td{border-bottom:1px solid var(--border);padding:5px 8px;text-align:left}
#cdb-topics td:nth-child(2),#cdb-topics td:nth-child(3){text-align:right;font-variant-numeric:tabular-nums}
#tab-cdb .body p{white-space:pre-line}
</style>
"""
SECTION = """  <section id="tab-cdb" class="hidden">
    <div class="count" style="margin-bottom:8px">Codeforces and LeetCode problems solved by Gemini in your Google Cloud and then checked there: each C++ solution was compiled, passed the samples, and matched a brute force on random tests. Every problem is scored against the Infosys questions with the same match % and prediction index as the other tabs. Statements are in our own words; open the link for the original.</div>
    <div class="count" id="cdb-status" style="margin-bottom:8px"></div>
    <details class="item"><summary><span class="t">Topics: Infosys questions vs cloud problems</span></summary><div class="body lc-wrap"><table id="cdb-topics"></table></div></details>
    <div class="controls">
      <input id="cdb-q" type="search" placeholder="Search id, title, pattern, Infosys question…">
      <select id="cdb-topic"><option value="">All topics</option></select>
      <select id="cdb-pat"><option value="">All patterns</option></select>
      <select id="cdb-src"><option value="">Codeforces + LeetCode</option><option value="cf">Codeforces</option><option value="lc">LeetCode</option></select>
      <select id="cdb-rat"><option value="">Any rating</option><option value="0">Under 1400</option><option value="1400">1400–1599</option><option value="1600">1600–1799</option><option value="1800">1800–1999</option><option value="2000">2000–2199</option><option value="2200">2200–2399</option><option value="2400">2400–2599</option></select>
      <select id="cdb-min"><option value="0">Any match %</option><option value="90">Match 90%+</option><option value="80">Match 80%+</option><option value="70">Match 70%+</option></select>
      <select id="cdb-sort"><option value="pred">Sort: prediction index</option><option value="match">Sort: match %</option><option value="rating">Sort: rating (easy first)</option><option value="rating_desc">Sort: rating (hard first)</option></select>
    </div>
    <div class="count" id="cdb-count"></div>
    <div id="cdb-list"></div>
    <div class="more"><button id="cdb-more">Show more</button></div>
  </section>

"""
html = re.sub(r'    <div class="section" id="voice-coach-info">.*?</div>\n', '', html, flags=re.S)
VOICE = """    <div class="section" id="voice-coach-info">
      <h2>Voice coach (new)</h2>
      <ul>
        <li>A live voice tutor that runs in your Google Cloud. You talk, it answers, quizzes you on patterns and reviews your C++. It knows every problem in this guide (8,851 including the cloud ones).</li>
        <li><b>Open it:</b> in Google Cloud Shell run <code>gcloud run services proxy voice-coach --region asia-south1 --port 8080</code>, then Web preview, port 8080. Your organisation blocks public links, so this private route is the one that works.</li>
        <li>Type your passcode, press <b>Check models</b>, then <b>Start talking</b> and allow the microphone.</li>
        <li>Try: "Quiz me on a DP problem rated 1600", "Explain the key idea of CF 1101C", "Review my code".</li>
        <li>Update it after new problems: <code>cd ~/infosys-sp-dse-interview-prep && git checkout voice-coach && git pull && cd voice-coach && bash deploy.sh project-12cc4aa5-86b0-4f15-be6</code></li>
      </ul>
    </div>
"""
a = '    <div class="section">\n      <h2>How to use this guide</h2>'
assert html.count(a) == 1
html = html.replace(a, VOICE + a)
BTN = '\n    <button role="tab" data-tab="cdb" aria-selected="false">Cloud DB (new)</button>'
anchor = '<button role="tab" data-tab="pb" aria-selected="false">Exam playbook (new)</button>'
assert html.count(anchor) == 1
html = html.replace(anchor, anchor + BTN)
i = html.find('</head>'); html = html[:i] + CSS + html[i:]
i = html.find('  <section id="tab-inf" class="hidden">'); assert i > 0; html = html[:i] + SECTION + html[i:]
js = open(os.path.join(HERE, 'cloud_tab.js'), encoding='utf-8').read()
i = html.rfind('</body>'); html = html[:i] + '<script id="cdb-js">\n' + js + '</script>\n' + html[i:]
open(os.path.join(out_dir, 'index.html'), 'w', encoding='utf-8').write(html)
print(len(items), 'problems', dict(src), 'index.html', len(html), 'data files', names,
      [os.path.getsize(os.path.join(out_dir, n)) for n in names])
print('match>=80%:', sum(r['match_pct'] >= 80 for r in items), ' >=90%:', sum(r['match_pct'] >= 90 for r in items))
