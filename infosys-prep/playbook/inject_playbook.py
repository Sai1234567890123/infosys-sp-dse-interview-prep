"""Add the "Exam playbook" tab to a guide page that already has the LeetCode tab.

playbook.md is converted to static HTML. {{tpl:name}} pulls a tested block out of templates.cpp and
{{count:Pattern}} is the number of LeetCode problems with that pattern in leetcode/web_lc_data.json.
Usage: python3 inject_playbook.py PAGE_HTML   (edits the page in place; run build_lc.py first)
"""
import html, json, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
page = sys.argv[1]
md = open(os.path.join(HERE, 'playbook.md'), encoding='utf-8').read()
cpp = open(os.path.join(HERE, 'templates.cpp'), encoding='utf-8').read()
TPL = {m.group(1): m.group(2).rstrip() for m in re.finditer(r'// == (\w+) ==\n(.*?)// == end ==', cpp, re.S)}
lc = json.load(open(os.path.join(HERE, '..', 'leetcode', 'web_lc_data.json'), encoding='utf-8'))
CNT = {}
for r in lc['items']:
    for p in r['patterns']:
        CNT[p] = CNT.get(p, 0) + 1


def inline(t):
    t = re.sub(r'\{\{count:([^}]+)\}\}', lambda m: str(CNT.get(m.group(1), 0)), t)
    out = []
    for part in re.split(r'(`[^`]+`)', t):
        if part.startswith('`') and part.endswith('`') and len(part) > 1:
            out.append('<code>' + html.escape(part[1:-1]) + '</code>')
        else:
            e = html.escape(part)
            e = re.sub(r'\*\*(.+?)\*\*', r'<b>\1</b>', e)
            out.append(e)
    return ''.join(out)


def slug(t):
    return 'pb-' + re.sub(r'[^a-z0-9]+', '-', t.lower()).strip('-')


lines = md.split('\n')
body, toc, i = [], [], 0
while i < len(lines):
    l = lines[i]
    if l.startswith('# '):
        i += 1; continue                                   # page title comes from the tab button
    if l.startswith('## '):
        t = l[3:].strip(); toc.append(t)
        body.append('<h2 id="%s">%s</h2>' % (slug(t), inline(t))); i += 1; continue
    if l.startswith('### '):
        body.append('<h3>%s</h3>' % inline(l[4:].strip())); i += 1; continue
    m = re.match(r'\{\{tpl:(\w+)\}\}$', l.strip())
    if m:
        body.append('<pre>%s</pre>' % html.escape(TPL[m.group(1)])); i += 1; continue
    if l.startswith('|'):
        rows = []
        while i < len(lines) and lines[i].startswith('|'):
            cells = [c.strip() for c in lines[i].strip().strip('|').split('|')]
            if not all(re.fullmatch(r':?-+:?', c) for c in cells): rows.append(cells)
            i += 1
        h = '<div class="tablewrap"><table class="pb-table"><thead><tr>' + ''.join('<th>%s</th>' % inline(c) for c in rows[0]) + '</tr></thead><tbody>'
        h += ''.join('<tr>' + ''.join('<td>%s</td>' % inline(c) for c in r) + '</tr>' for r in rows[1:])
        body.append(h + '</tbody></table></div>'); continue
    if re.match(r'^\d+\. ', l):
        items = []
        while i < len(lines) and re.match(r'^\d+\. ', lines[i]):
            items.append(re.sub(r'^\d+\. ', '', lines[i])); i += 1
        body.append('<ol>' + ''.join('<li>%s</li>' % inline(x) for x in items) + '</ol>'); continue
    if l.startswith('- '):
        items = []
        while i < len(lines) and lines[i].startswith('- '):
            items.append(lines[i][2:]); i += 1
        body.append('<ul>' + ''.join('<li>%s</li>' % inline(x) for x in items) + '</ul>'); continue
    if l.strip():
        para = [l]; i += 1
        while i < len(lines) and lines[i].strip() and not re.match(r'^(#|\||- |\d+\. |\{\{tpl)', lines[i]):
            para.append(lines[i]); i += 1
        body.append('<p>%s</p>' % inline(' '.join(para))); continue
    i += 1

nav = '<nav class="pb-toc" aria-label="Playbook sections">' + ''.join(
    '<a href="#%s">%s</a>' % (slug(t), html.escape(t)) for t in toc) + '</nav>'
SECTION = ('  <section id="tab-pb" class="hidden">\n    <div class="pb">' + nav + '\n' + '\n'.join(body) +
           '\n    </div>\n  </section>\n\n')
CSS = """<style id="pb-css">
.pb{background:var(--surface);border:1px solid var(--border);border-radius:10px;padding:16px}
.pb h2{scroll-margin-top:90px;font-size:19px;margin:26px 0 8px;padding-top:6px;border-top:1px solid var(--border)}
.pb h2:first-of-type{border-top:0;margin-top:8px}
.pb h3{font-size:15px;margin:18px 0 6px;color:var(--accent)}
.pb p,.pb li{overflow-wrap:anywhere}
.pb ul,.pb ol{padding-left:20px;margin:0 0 10px}
.pb code{font:13px ui-monospace,Menlo,Consolas,monospace;background:var(--accent-soft);padding:0 4px;border-radius:4px}
.pb-table td,.pb-table th{font-size:13.5px}
.pb-table code{white-space:pre-wrap}
.pb-toc{display:flex;flex-wrap:wrap;gap:6px;margin:0 0 6px}
.pb-toc a{border:1px solid var(--accent);background:var(--accent-soft);color:var(--accent);border-radius:999px;padding:4px 10px;font-size:13px;text-decoration:none}
@media (max-width:640px){.pb h2{scroll-margin-top:170px}.pb{padding:12px}.pb-table td,.pb-table th{font-size:12.5px}}
</style>
"""
JS = """<script id="pb-js">
document.querySelectorAll('nav.tabs button').forEach(b => b.addEventListener('click', () => {
  document.getElementById('tab-pb').classList.toggle('hidden', b.dataset.tab !== 'pb');
}));
</script>
"""
BTN = '\n    <button role="tab" data-tab="pb" aria-selected="false">Exam playbook (new)</button>'

h = open(page, encoding='utf-8').read()
assert 'id="tab-pb"' not in h, 'page already has the playbook tab'
anchor = '<button role="tab" data-tab="lc" aria-selected="false">LeetCode (new)</button>'
assert h.count(anchor) == 1, 'run build_lc.py first'
h = h.replace(anchor, anchor + BTN)
i = h.find('</head>'); h = h[:i] + CSS + h[i:]
i = h.find('  <section id="tab-inf" class="hidden">'); h = h[:i] + SECTION + h[i:]
i = h.rfind('</body>'); h = h[:i] + JS + h[i:]
open(page, 'w', encoding='utf-8').write(h)
print('playbook added:', len(TPL), 'templates,', len(toc), 'sections')
