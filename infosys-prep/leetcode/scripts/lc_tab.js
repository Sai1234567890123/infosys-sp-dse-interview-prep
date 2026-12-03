// LeetCode tab: LeetCode problems for every Infosys topic, with the same cards and scores as the Codeforces tabs
(function(){
  const L = JSON.parse(document.getElementById('datalc').textContent);
  const R = L.items;
  const $ = id => document.getElementById(id);
  // Helpers (copies of the main page's, which live inside its own closure)
  const el = (tag, cls, text) => { const e = document.createElement(tag); if (cls) e.className = cls; if (text != null) e.textContent = text; return e; };
  const PAGE = 60;
  function listOrPara(parent, text) {
    if (!text) return;
    const lines = text.split('\n').filter(s => s.trim());
    if (lines.length > 1 && /^\s*\d+[.)]/.test(lines[0])) {
      const ol = el('ol'); lines.forEach(l => ol.append(el('li', '', l.replace(/^\s*\d+[.)]\s*/, '')))); parent.append(ol);
    } else { parent.append(el('p', '', text)); }
  }
  function section(parent, title, text, pre) {
    if (!text) return;
    parent.append(el('h4', '', title));
    if (pre) parent.append(el('pre', '', text)); else listOrPara(parent, text);
  }
  function paged(listEl, countEl, moreBtn, items, render) {
    let n = 0;
    listEl.replaceChildren();
    const more = () => {
      items.slice(n, n + PAGE).forEach(x => listEl.append(render(x)));
      n = Math.min(items.length, n + PAGE);
      countEl.textContent = 'Showing ' + n + ' of ' + items.length;
      moreBtn.classList.toggle('hidden', n >= items.length);
    };
    more();
    return {reset: more};
  }
  function ratingOk(v, rat) {
    if (rat === '') return true;
    if (!v) return false;
    if (rat === '0') return v < 1400;
    const lo = +rat; return v >= lo && v < lo + 200;
  }
  function sortBy(list, how) {
    if (how === 'pred') return list.slice().sort((a, b) => b.prediction_index - a.prediction_index);
    if (how === 'match') return list.slice().sort((a, b) => b.match_pct - a.match_pct);
    if (how === 'rating') return list.slice().sort((a, b) => (a.rating || 1e9) - (b.rating || 1e9));
    return list;
  }
  function fillPatterns(sel, items) {
    [...new Set(items.flatMap(q => q.patterns))].sort().forEach(p => { const o = el('option', '', p); o.value = p; sel.append(o); });
  }
  // Show/hide this tab alongside the existing tab buttons (the original handler only knows the older tabs).
  document.querySelectorAll('nav.tabs button').forEach(b => b.addEventListener('click', () => {
    $('tab-lc').classList.toggle('hidden', b.dataset.tab !== 'lc');
  }));
  const st = {q: '', topic: '', pat: '', diff: '', rat: '', linked: false, sort: 'order'};

  // Topic overview: Infosys question count per topic next to the LeetCode count, click to filter
  const tb = $('lc-topics');
  const head = el('tr'); ['Infosys topic', 'Infosys Qs', 'LeetCode problems', ''].forEach(t => head.append(el('th', '', t)));
  tb.append(head);
  L.topics.forEach(t => {
    const tr = el('tr');
    const b = el('button', 'lc-pick', 'Show');
    b.addEventListener('click', () => { $('lc-topic').value = t.topic; st.topic = t.topic; refresh(); $('lc-count').scrollIntoView({behavior: 'smooth', block: 'start'}); });
    const c = el('td'); c.append(b);
    tr.append(el('td', '', t.topic), el('td', '', String(t.infosys)), el('td', '', String(t.lc)), c);
    tb.append(tr);
  });
  const ts = $('lc-topic');
  L.topics.forEach(t => { const o = el('option', '', t.topic + ' (' + t.lc + ')'); o.value = t.topic; ts.append(o); });
  fillPatterns($('lc-pat'), R);

  function match(r) {
    if (st.topic && !r.topics.includes(st.topic)) return false;
    if (st.pat && !r.patterns.includes(st.pat)) return false;
    if (st.diff && r.difficulty !== st.diff) return false;
    if (!ratingOk(r.rating, st.rat)) return false;
    if (st.linked && !r.linked_infosys.length) return false;
    if (st.q && ![r.id, r.title, r.brief, r.patterns, r.topics, r.nearest_infosys_question, r.linked_infosys].join(' ').toLowerCase().includes(st.q)) return false;
    return true;
  }
  function order(list) {
    if (st.sort === 'order') return list.slice().sort((a, b) => a.order - b.order);
    if (st.sort === 'num') return list.slice().sort((a, b) => +a.id - +b.id);
    if (st.sort === 'rating_desc') return list.slice().sort((a, b) => b.rating - a.rating);
    return sortBy(list, st.sort);
  }
  const dcls = {Easy: 'ok', Medium: '', Hard: 'warn'};
  function render(r) {
    const d = el('details', 'item');
    const s = el('summary');
    s.append(el('span', 'badge', 'LC ' + r.id), el('span', 't', r.title));
    s.append(el('span', 'badge ' + (dcls[r.difficulty] || ''), r.difficulty), el('span', 'badge', 'Rating ' + r.rating + (r.rating_src === 'contest' ? '' : '*')));
    s.append(el('span', 'badge', 'Match ' + r.match_pct + '%'), el('span', 'badge', 'Pred ' + r.prediction_index));
    if (r.linked_infosys.length) s.append(el('span', 'badge ok', 'Asked in Infosys form'));
    d.append(s);
    const b = el('div', 'body');
    b.append(el('p', 'meta', 'Topics: ' + r.topics.join(', ') + ' · Rating ' + (r.rating_src === 'contest' ? 'from LeetCode contest data (zerotrac)' : 'is an estimate (*) on the same scale')));
    b.append(el('p', 'meta', 'Patterns: ' + r.patterns.join(', ')));
    if (r.nearest_infosys_question) b.append(el('p', 'meta', 'Closest Infosys question: ' + r.nearest_infosys_question));
    if (r.linked_infosys.length) section(b, 'Linked Infosys questions', r.linked_infosys.join('\n') + (r.infosys_link ? '\n' + r.infosys_link : ''));
    section(b, 'Brief', r.brief);
    section(b, 'Key idea', r.key_idea);
    section(b, 'Solution steps', r.steps);
    section(b, 'Complexity', r.complexity);
    section(b, 'Dry run', r.dry_run, true);
    section(b, 'C++', r.cpp, true);
    b.append(el('p', 'meta', r.tested === 'examples+brute' ? 'Checked: passes all LeetCode examples and a random brute-force comparison.'
      : r.tested === 'examples' ? 'Checked: passes all LeetCode examples.' : 'Not run against tests' + (r.note ? '' : '.')));
    if (r.note) section(b, 'Note', r.note);
    const a = el('a', '', 'Open on LeetCode'); a.href = r.url; a.target = '_blank'; a.rel = 'noopener noreferrer';
    b.append(el('p'), a);
    d.append(b);
    return d;
  }
  let pager = null;
  function refresh() { pager = paged($('lc-list'), $('lc-count'), $('lc-more'), order(R.filter(match)), render); }
  $('lc-more').addEventListener('click', () => pager.reset());
  $('lc-q').addEventListener('input', e => { st.q = e.target.value.trim().toLowerCase(); refresh(); });
  ts.addEventListener('change', e => { st.topic = e.target.value; refresh(); });
  $('lc-pat').addEventListener('change', e => { st.pat = e.target.value; refresh(); });
  $('lc-diff').addEventListener('change', e => { st.diff = e.target.value; refresh(); });
  $('lc-rat').addEventListener('change', e => { st.rat = e.target.value; refresh(); });
  $('lc-linked').addEventListener('change', e => { st.linked = e.target.checked; refresh(); });
  $('lc-sort').addEventListener('change', e => { st.sort = e.target.value; refresh(); });
  $('lc-status').textContent = L.status;
  refresh();
})();
