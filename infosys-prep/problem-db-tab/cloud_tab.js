// Cloud DB tab: problems solved and tested by the problem-db pipeline (Gemini + g++ in Google Cloud),
// each scored against the Infosys questions with the same match % / prediction index formula as the other tabs.
// The data is large, so it lives in cloud_db.json next to this page and loads the first time the tab opens.
(function(){
  const $ = id => document.getElementById(id);
  const el = (tag, cls, text) => { const e = document.createElement(tag); if (cls) e.className = cls; if (text != null) e.textContent = text; return e; };
  const PAGE = 60;
  let D = null, R = [], loading = false, pager = null;
  const st = {q: '', topic: '', pat: '', src: '', rat: '', min: 0, sort: 'pred'};
  function listOrPara(parent, text) {
    if (!text) return;
    if (Array.isArray(text)) text = text.join('\n');
    const lines = String(text).split('\n').filter(s => s.trim());
    if (lines.length > 1 && /^\s*\d+[.)]/.test(lines[0])) {
      const ol = el('ol'); lines.forEach(l => ol.append(el('li', '', l.replace(/^\s*\d+[.)]\s*/, '')))); parent.append(ol);
    } else { parent.append(el('p', '', text)); }
  }
  function section(parent, title, text, pre) {
    if (!text) return;
    parent.append(el('h4', '', title));
    if (pre) parent.append(el('pre', '', text)); else listOrPara(parent, text);
  }
  function ratingOk(v, rat) {
    if (rat === '') return true;
    if (!v) return false;
    if (rat === '0') return v < 1400;
    const lo = +rat; return v >= lo && v < lo + 200;
  }
  document.querySelectorAll('nav.tabs button').forEach(b => b.addEventListener('click', () => {
    const on = b.dataset.tab === 'cdb';
    $('tab-cdb').classList.toggle('hidden', !on);
    if (on) load();
  }));
  function load() {
    if (D || loading) return;
    loading = true;
    $('cdb-status').textContent = 'Loading the cloud problems…';
    const get = u => fetch(u).then(r => { if (!r.ok) throw new Error(r.status); return r.json(); });
    get('cloud_db.json').then(d => Promise.all((d.parts || []).map(get)).then(ps => {
      D = d; R = d.items || [].concat(...ps); setup();
    })).catch(() => {
      loading = false;
      $('cdb-status').textContent = 'Could not load the cloud_db files. They must sit in the same folder as this page, and the page must be opened from the published link (a browser blocks loading it from a file on disk).';
    });
  }
  function setup() {
    const tb = $('cdb-topics');
    const head = el('tr'); ['Infosys topic', 'Infosys Qs', 'Cloud problems', ''].forEach(t => head.append(el('th', '', t)));
    tb.append(head);
    D.topics.forEach(t => {
      const tr = el('tr');
      const b = el('button', 'lc-pick', 'Show');
      b.addEventListener('click', () => { $('cdb-topic').value = t.topic; st.topic = t.topic; refresh(); $('cdb-count').scrollIntoView({behavior: 'smooth', block: 'start'}); });
      const c = el('td'); c.append(b);
      tr.append(el('td', '', t.topic), el('td', '', String(t.infosys)), el('td', '', String(t.n)), c);
      tb.append(tr);
    });
    D.topics.forEach(t => { const o = el('option', '', t.topic + ' (' + t.n + ')'); o.value = t.topic; $('cdb-topic').append(o); });
    [...new Set(R.flatMap(q => q.patterns))].sort().forEach(p => { const o = el('option', '', p); o.value = p; $('cdb-pat').append(o); });
    $('cdb-status').textContent = D.status;
    $('cdb-q').addEventListener('input', e => { st.q = e.target.value.trim().toLowerCase(); refresh(); });
    $('cdb-topic').addEventListener('change', e => { st.topic = e.target.value; refresh(); });
    $('cdb-pat').addEventListener('change', e => { st.pat = e.target.value; refresh(); });
    $('cdb-src').addEventListener('change', e => { st.src = e.target.value; refresh(); });
    $('cdb-rat').addEventListener('change', e => { st.rat = e.target.value; refresh(); });
    $('cdb-min').addEventListener('change', e => { st.min = +e.target.value; refresh(); });
    $('cdb-sort').addEventListener('change', e => { st.sort = e.target.value; refresh(); });
    $('cdb-more').addEventListener('click', () => pager());
    refresh();
  }
  function match(r) {
    if (st.src && r.src !== st.src) return false;
    if (st.topic && !r.topics.includes(st.topic)) return false;
    if (st.pat && !r.patterns.includes(st.pat)) return false;
    if (!ratingOk(r.rating, st.rat)) return false;
    if (r.match_pct < st.min) return false;
    if (st.q && ![r.id, r.title, r.brief, r.patterns, r.topics, r.nearest_infosys_question].join(' ').toLowerCase().includes(st.q)) return false;
    return true;
  }
  function order(list) {
    const s = list.slice();
    if (st.sort === 'match') return s.sort((a, b) => b.match_pct - a.match_pct || b.prediction_index - a.prediction_index);
    if (st.sort === 'rating') return s.sort((a, b) => (a.rating || 1e9) - (b.rating || 1e9));
    if (st.sort === 'rating_desc') return s.sort((a, b) => (b.rating || 0) - (a.rating || 0));
    return s.sort((a, b) => b.prediction_index - a.prediction_index || b.match_pct - a.match_pct);
  }
  function render(r) {
    const d = el('details', 'item');
    const s = el('summary');
    s.append(el('span', 'badge', r.id), el('span', 't', r.title));
    if (r.rating) s.append(el('span', 'badge', 'Rating ' + r.rating));
    s.append(el('span', 'badge', 'Match ' + r.match_pct + '%'), el('span', 'badge', 'Pred ' + r.prediction_index));
    d.append(s);
    let built = false;
    d.addEventListener('toggle', () => {
      if (!d.open || built) return;
      built = true;
      const b = el('div', 'body');
      b.append(el('p', 'meta', (r.src === 'cf' ? 'Codeforces' : 'LeetCode' + (r.difficulty ? ' ' + r.difficulty : '')) + ' · Topics: ' + r.topics.join(', ')));
      b.append(el('p', 'meta', 'Patterns: ' + r.patterns.join(', ')));
      if (r.nearest_infosys_question) b.append(el('p', 'meta', 'Closest Infosys question: ' + r.nearest_infosys_question));
      section(b, 'Brief', r.brief);
      section(b, 'Problem (in our words)', r.statement);
      section(b, 'Key idea', r.key_idea);
      section(b, 'Solution steps', r.steps);
      section(b, 'Complexity', r.complexity);
      section(b, 'Dry run', r.dry_run, true);
      section(b, 'C++', r.cpp, true);
      (r.tests || []).forEach((t, i) => section(b, 'Test ' + (i + 1), 'Input:\n' + t.input + '\nOutput:\n' + t.output, true));
      b.append(el('p', 'meta', r.src === 'lc'
        ? 'Checked in the cloud: passes the LeetCode examples and a random brute-force comparison (through a small stdin driver that is not shown).'
        : 'Checked in the cloud: passes the samples and a random brute-force comparison. Where many answers are valid, your output may differ from the test output and still be right.'));
      if (r.notes) section(b, 'Note', r.notes);
      const a = el('a', '', r.src === 'cf' ? 'Open on Codeforces' : 'Open on LeetCode'); a.href = r.url; a.target = '_blank'; a.rel = 'noopener noreferrer';
      b.append(el('p'), a);
      d.append(b);
    });
    return d;
  }
  function refresh() {
    const items = order(R.filter(match));
    let n = 0;
    $('cdb-list').replaceChildren();
    pager = () => {
      items.slice(n, n + PAGE).forEach(x => $('cdb-list').append(render(x)));
      n = Math.min(items.length, n + PAGE);
      $('cdb-count').textContent = 'Showing ' + n + ' of ' + items.length;
      $('cdb-more').classList.toggle('hidden', n >= items.length);
    };
    pager();
  }
})();
