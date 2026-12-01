"""Build the LeetCode tab data and inject the tab into the guide page.

Inputs: leetcode/selected.json (from select.py), leetcode/notes/notes_*.jsonl and leetcode/solutions/<id>.cpp (from the
workers), the Infosys question data (scored with score_kumar_k.score, same formula as the CF and Kumar K lists).
Usage: python3 build_lc.py BASE_HTML OUT_HTML
  BASE_HTML = the guide page without the LeetCode tab (backups/website_index_before_leetcode_20261201.html)
Writes leetcode/web_lc_data.json and leetcode/leetcode_problems.csv, and OUT_HTML with the new tab.
"""
import os, csv, glob, json, re, sys, collections
HERE = os.path.dirname(os.path.abspath(__file__))
LCD = os.path.join(HERE, '..')
D = '/mnt/project-files/infosys-prep/'
_a = sys.argv; sys.argv = [_a[0]]
sys.path.insert(0, '/home/user/infosys-sp-dse-interview-prep/infosys-prep/scripts')
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'scripts'))  # repo layout: infosys-prep/scripts
import score_kumar_k as S
sys.argv = _a

sel = json.load(open(os.path.join(LCD, 'selected.json')))
notes = {}
for f in sorted(glob.glob(os.path.join(LCD, 'notes', 'notes_*.jsonl'))):
    for line in open(f, encoding='utf-8'):
        line = line.strip()
        if not line: continue
        try: o = json.loads(line)
        except Exception: print('bad line in', f); continue
        notes[str(o['id'])] = o

VALID_P = {p for q in S.inf for p in q['_p']} | {'Binary-search-on-answer', 'DP-optimization', 'Geometry'}
items = []
for o in sel:
    n = notes.get(o['id'])
    if not n: continue
    cpp_f = os.path.join(LCD, 'solutions', o['id'] + '.cpp')
    cpp = open(cpp_f, encoding='utf-8').read().split('// ---- tests ----')[0].rstrip() if os.path.exists(cpp_f) else ''
    pats = [p for p in n.get('pats', []) if p in VALID_P] or o['pats']
    topics = n.get('topics') or o['topics']
    rating = int(o['zr'] or n.get('rating') or o['est'])
    m, near, pred = S.score(set(pats), set(topics), rating)
    items.append(dict(id=o['id'], title=o['title'], url='https://leetcode.com/problems/%s/' % o['slug'],
                      difficulty=o['diff'], rating=rating, rating_src='contest' if o['zr'] else 'estimate',
                      patterns=pats, topics=topics, lc_tags=o['tags'], brief=n.get('brief', ''), key_idea=n.get('key', ''),
                      steps=n.get('steps', ''), complexity=n.get('cx', ''), dry_run=n.get('dry', ''), cpp=cpp,
                      tested=n.get('tested', 'untested') if cpp else 'untested', note=n.get('note', ''),
                      linked_infosys=o['refs'], infosys_link=n.get('infosys_link', ''), match_pct=m,
                      prediction_index=pred, nearest_infosys_question=near, order=o['order']))

tc = collections.Counter(t.strip() for q in S.inf for t in q['all_topics'].split(',') if t.strip())
tc.pop('SQL', None); tc.pop('Other', None)
lcc = collections.Counter(t for r in items for t in r['topics'])
topics = [dict(topic=t, infosys=c, lc=lcc.get(t, 0)) for t, c in tc.most_common()]
done, total = len(items), len(sel)
status = ('All %d problems are in.' % total) if done >= total else \
    ('%d of %d problems are in so far (most important first). The rest are being added.' % (done, total))
data = dict(items=items, topics=topics, status=status)
json.dump(data, open(os.path.join(LCD, 'web_lc_data.json'), 'w'), ensure_ascii=False)
with open(os.path.join(LCD, 'leetcode_problems.csv'), 'w', newline='', encoding='utf-8') as f:
    cols = ['order', 'id', 'title', 'url', 'difficulty', 'rating', 'rating_src', 'topics', 'patterns', 'match_pct',
            'prediction_index', 'nearest_infosys_question', 'linked_infosys', 'brief', 'key_idea', 'steps', 'complexity',
            'dry_run', 'tested', 'note', 'cpp']
    w = csv.writer(f); w.writerow(cols)
    for r in items:
        w.writerow([', '.join(r[c]) if isinstance(r[c], list) else r[c] for c in cols])

if len(sys.argv) < 3: print(done, 'items; no HTML written'); sys.exit()
base, out = sys.argv[1], sys.argv[2]
html = open(base, encoding='utf-8').read()
assert 'id="tab-lc"' not in html, 'base already has the LeetCode tab'
js = open(os.path.join(HERE, 'lc_tab.js'), encoding='utf-8').read()
CSS = """<style id="lc-css">
#lc-topics{border-collapse:collapse;width:100%;max-width:640px;margin:0 0 14px;font-size:14px}
#lc-topics th,#lc-topics td{border-bottom:1px solid var(--border);padding:5px 8px;text-align:left}
#lc-topics td:nth-child(2),#lc-topics td:nth-child(3){text-align:right;font-variant-numeric:tabular-nums}
.lc-pick{border:1px solid var(--accent);background:var(--accent-soft);color:var(--accent);border-radius:999px;padding:3px 10px;cursor:pointer;font:inherit;font-size:13px;min-height:30px}
.lc-wrap{overflow-x:auto}
#tab-lc label.lc-chk{display:inline-flex;align-items:center;gap:8px;font-size:14px;width:auto}
#tab-lc label.lc-chk input{width:18px;height:18px;min-height:0;flex:0 0 auto;margin:0}
#tab-lc .body p{white-space:pre-line}
</style>
"""
SECTION = """  <section id="tab-lc" class="hidden">
    <div class="count" style="margin-bottom:8px">LeetCode problems for every topic seen in the Infosys SP/DSE questions (945 sheet + 2026 papers), chosen the same way as the Codeforces and Kumar K lists. Each has pattern, rating, key idea, steps, complexity, dry run and tested C++, plus match % and prediction index from the same formula. Problems marked "Asked in Infosys form" are already linked to a real Infosys question. Statements are summarised; open LeetCode for the full text.</div>
    <div class="count" id="lc-status" style="margin-bottom:8px"></div>
    <details class="item" open><summary><span class="t">Topics: Infosys questions vs LeetCode problems</span></summary><div class="body lc-wrap"><table id="lc-topics"></table></div></details>
    <div class="controls">
      <input id="lc-q" type="search" placeholder="Search number, title, pattern, Infosys question…">
      <select id="lc-topic"><option value="">All topics</option></select>
      <select id="lc-pat"><option value="">All patterns</option></select>
      <select id="lc-diff"><option value="">Any difficulty</option><option>Easy</option><option>Medium</option><option>Hard</option></select>
      <select id="lc-rat"><option value="">Any rating</option><option value="0">Under 1400</option><option value="1400">1400–1599</option><option value="1600">1600–1799</option><option value="1800">1800–1999</option><option value="2000">2000–2199</option><option value="2200">2200–2399</option><option value="2400">2400–2599</option></select>
      <select id="lc-sort"><option value="order">Sort: study priority</option><option value="pred">Sort: prediction index</option><option value="match">Sort: match %</option><option value="rating">Sort: rating (easy first)</option><option value="rating_desc">Sort: rating (hard first)</option><option value="num">Sort: LeetCode number</option></select>
      <label class="lc-chk"><input type="checkbox" id="lc-linked"> Only ones linked to Infosys questions</label>
    </div>
    <div class="count" id="lc-count"></div>
    <div id="lc-list"></div>
    <div class="more"><button id="lc-more">Show more</button></div>
  </section>

"""
BTN = '\n    <button role="tab" data-tab="lc" aria-selected="false">LeetCode (new)</button>'
def ins_before(h, marker, text, last=False):
    i = h.rfind(marker) if last else h.find(marker)
    assert i >= 0, marker
    return h[:i] + text + h[i:]
html = ins_before(html, '</head>', CSS)
anchor = '<button role="tab" data-tab="y2026" aria-selected="false">2026 papers (new)</button>'
assert html.count(anchor) == 1
html = html.replace(anchor, anchor + BTN)
html = ins_before(html, '  <section id="tab-inf" class="hidden">', SECTION)
payload = json.dumps(data, ensure_ascii=False).replace('</', '<\\/')
html = ins_before(html, '</body>', '<script id="datalc" type="application/json">' + payload + '</script>\n<script id="lc-js">\n' + js + '</script>\n', last=True)
open(out, 'w', encoding='utf-8').write(html)
print(done, 'of', total, 'items; written', out, len(html))
