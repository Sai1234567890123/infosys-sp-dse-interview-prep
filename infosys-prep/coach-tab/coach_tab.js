// Voice coach tab: talk to a coding coach inside the guide. Speech in (dictation), Claude reasoning (sample)
// with tools that search every problem in this guide, speech out (Claude voice via tts, or the browser voice
// for speeds above 1.5x). Modes and coaching rules come from the Gemini voice coach (voice-coach/server/prompts.py).
(function(){
  const $ = id => document.getElementById(id);
  const el = (tag, cls, text) => { const e = document.createElement(tag); if (cls) e.className = cls; if (text != null) e.textContent = text; return e; };
  document.querySelectorAll('nav.tabs button').forEach(b => b.addEventListener('click', () => {
    $('tab-coach').classList.toggle('hidden', b.dataset.tab !== 'coach');
  }));
  // This tab thinks with Claude, which only exists when the page is opened from its claude.ai link.
  // On the public website, hide it: the Gemini "Voice coach (live)" tab works there instead.
  window.addEventListener('load', () => setTimeout(() => {
    if (window.claude) return;
    const btn = document.querySelector('nav.tabs button[data-tab="coach"]');
    if (btn && document.querySelector('nav.tabs button[data-tab="vcoach"]')) btn.classList.add('hidden');
  }, 1500));

  // ---------- knowledge: every problem on this page ----------
  let DOCS = null, cloudLoading = null;
  const J = id => { const s = document.getElementById(id); try { return s ? JSON.parse(s.textContent) : null; } catch (e) { return null; } };
  const str = v => v == null ? '' : Array.isArray(v) ? v.join(', ') : String(v);
  function add(list, src, o) {
    list.push({id: o.id, src, title: str(o.title), rating: o.rating || null, patterns: str(o.patterns), topics: str(o.topics),
      brief: str(o.brief), statement: str(o.statement), sample: str(o.sample), key_idea: str(o.key_idea), steps: str(o.steps),
      complexity: str(o.complexity), dry_run: str(o.dry_run), cpp: str(o.cpp), notes: str(o.notes), url: str(o.url),
      near: str(o.near)});
  }
  function buildDocs() {
    if (DOCS) return DOCS;
    const L = [], d = J('data') || {}, y = J('data2026') || {}, lc = J('datalc') || {};
    (d.inf || []).forEach(q => add(L, 'Infosys sheet', {id: q.id, title: q.title, rating: q.cf_rating, patterns: q.patterns,
      topics: q.primary_topic, brief: q.brief, statement: q.statement, sample: q.sample, key_idea: q.key_idea, steps: q.solution,
      complexity: q.complexity, dry_run: q.dry_run, cpp: q.cpp, notes: q.notes}));
    [['cf', 'Codeforces DP'], ['greedy', 'Codeforces greedy']].forEach(([k, lab]) => (d[k] || []).forEach(q => add(L, lab, {
      id: 'CF ' + q.cf_id, title: q.name, rating: q.rating, patterns: q.patterns, topics: q.tags, brief: q.brief, key_idea: q.key_idea,
      steps: q.solution, complexity: q.complexity, dry_run: q.dry_run, cpp: q.cpp, url: q.url, near: q.nearest_infosys_question})));
    [['kgreedy', 'KG', 'Kumar K greedy'], ['kdp', 'KDP', 'Kumar K DP']].forEach(([k, p, lab]) => (d[k] || []).forEach(q => add(L, lab, {
      id: p + ' ' + q.sheet_id, title: q.brief ? q.brief.slice(0, 80) : '', rating: q.rating, patterns: q.patterns, topics: q.topics,
      brief: q.brief, key_idea: q.key_idea || q.solution, steps: q.steps, complexity: q.complexity, dry_run: q.dry_run,
      cpp: q.cpp || q.code, near: q.nearest_infosys_question})));
    (y.questions || []).forEach(q => add(L, 'Infosys 2026 paper', {id: q.id, title: q.title, topics: q.topic, statement: q.statement,
      sample: q.sample, key_idea: q.approach, cpp: q.cpp, notes: [q.date, q.shift, q.note].filter(Boolean).join(' · ')}));
    (lc.items || []).forEach(q => add(L, 'LeetCode', {id: 'LC ' + q.id, title: q.title, rating: q.rating, patterns: q.patterns,
      topics: q.topics, brief: q.brief, key_idea: q.key_idea, steps: q.steps, complexity: q.complexity, dry_run: q.dry_run,
      cpp: q.cpp, notes: q.note, url: q.url, near: q.nearest_infosys_question}));
    DOCS = L;
    return L;
  }
  function loadCloud() {
    if (cloudLoading) return cloudLoading;
    const get = u => fetch(u).then(r => { if (!r.ok) throw new Error(r.status); return r.json(); });
    cloudLoading = get('cloud_db.json').then(m => Promise.all((m.parts || []).map(get))).then(ps => {
      const seen = new Set(buildDocs().map(x => x.id));
      [].concat(...ps).forEach(q => { if (!seen.has(q.id)) add(DOCS, 'Cloud DB (' + (q.src === 'cf' ? 'Codeforces' : 'LeetCode') + ')', {
        id: q.id, title: q.title, rating: q.rating, patterns: q.patterns, topics: q.topics, brief: q.brief, statement: q.statement,
        key_idea: q.key_idea, steps: q.steps, complexity: q.complexity, dry_run: q.dry_run, cpp: q.cpp, notes: q.notes, url: q.url,
        near: q.nearest_infosys_question}); });
      return DOCS.length;
    }).catch(() => buildDocs().length);
    return cloudLoading;
  }
  const norm = s => s.toLowerCase().replace(/\s+/g, ' ').trim();
  function search(query, k) {
    const docs = buildDocs(), q = norm(query || '');
    const exact = docs.find(x => norm(x.id) === q);
    if (exact) return [exact];
    const words = q.split(/[^a-z0-9+]+/).filter(w => w.length > 1);
    const scored = [];
    for (const x of docs) {
      const t = norm(x.title), meta = norm(x.patterns + ' ' + x.topics), body = norm(x.brief + ' ' + x.key_idea);
      let s = 0;
      for (const w of words) { if (t.includes(w)) s += 3; if (meta.includes(w)) s += 2; if (body.includes(w)) s += 1; }
      if (q && t.includes(q)) s += 6;
      if (s) scored.push([s, x]);
    }
    return scored.sort((a, b) => b[0] - a[0]).slice(0, k || 5).map(a => a[1]);
  }
  const brief = x => ({id: x.id, source: x.src, title: x.title, rating: x.rating, patterns: x.patterns, brief: x.brief.slice(0, 300),
    closest_infosys: x.near || undefined});
  const cut = (s, n) => s.length > n ? s.slice(0, n) + ' …(cut)' : s;
  const playbook = () => { const p = document.querySelector('#tab-pb .pb'); return p ? p.innerText : ''; };

  const TOOLS = [
    {name: 'search_problems', description: 'Search every problem in the guide (Infosys sheet Q0123, 2026 papers like N29-02, Codeforces "CF 520B", LeetCode "LC 300", Kumar K "KG 12q"/"KDP 5q", Cloud DB) by id, title, pattern or description. Returns short matches.',
      inputSchema: {type: 'object', properties: {query: {type: 'string'}, k: {type: 'integer', description: '1 to 8, default 5'}}, required: ['query']},
      execute: async ({query, k}) => { await loadCloud(); return search(String(query || ''), Math.min(8, Math.max(1, +k || 5))).map(brief); }},
    {name: 'get_problem', description: 'Full notes for one problem id: statement, key idea, steps, complexity, dry run, notes and C++. Also shows it on the user\'s screen.',
      inputSchema: {type: 'object', properties: {id: {type: 'string'}}, required: ['id']},
      execute: async ({id}) => { await loadCloud(); const x = search(String(id || ''), 1)[0];
        if (!x) throw new Error('No problem with that id');
        showCard(x);
        return {id: x.id, source: x.src, title: x.title, rating: x.rating, patterns: x.patterns, statement: cut(x.statement || x.brief, 2500),
          sample: cut(x.sample, 800), key_idea: x.key_idea, steps: cut(x.steps, 1500), complexity: x.complexity,
          dry_run: cut(x.dry_run, 1200), notes: cut(x.notes, 600), cpp: cut(x.cpp, 5000), closest_infosys: x.near}; }},
    {name: 'get_playbook', description: 'Search the Exam playbook (constraints to algorithm table, signal to pattern table, C++ speed kit, templates, how to pass hidden tests).',
      inputSchema: {type: 'object', properties: {query: {type: 'string'}}, required: ['query']},
      execute: ({query}) => { const t = playbook(); const ws = norm(String(query || '')).split(' ').filter(w => w.length > 2);
        const paras = t.split(/\n(?=[A-Z0-9"])/); const hit = paras.map(p => [ws.filter(w => p.toLowerCase().includes(w)).length, p])
          .sort((a, b) => b[0] - a[0]).slice(0, 4).map(a => cut(a[1], 1500)); return hit.join('\n---\n') || 'Nothing found'; }},
  ];

  const MODES = {
    coach: `MODE: COACH (Socratic). Do not give the full solution straight away.
1. Make sure the problem is understood: ask the user to restate it, or ask what the constraints suggest.
2. Ask ONE short question at a time and wait ("What happens if we sort first?", "What would your DP state be?").
3. Judge each answer honestly: what is right, what is missing, the drawback (wrong complexity, missed edge case, a counterexample).
4. Hint in steps: pattern cue, then key idea, then state/transition, then full approach. If the user says "just tell me" or is stuck after two hints, explain fully.
5. End each problem with: the pattern, the one-line cue to recognise it next time, the edge cases that break tests, one thing to improve, and a similar problem to practise.`,
    explain: `MODE: EXPLAIN. Answer directly and completely: pattern, why it works, steps, complexity, a short dry run, edge cases, and the C++. End with one quick check question.`,
    quiz: `MODE: QUIZ / MOCK INTERVIEW. Act like an Infosys interviewer. Pick a likely exam problem with search_problems (prefer 2026 papers and Infosys sheet questions), state it, and ask the user to explain their approach. Ask follow-ups on complexity, edge cases and alternatives. At the end score them out of 10 on understanding, approach, complexity and communication, and say what to improve.`,
    review: `MODE: CODE REVIEW. The user's C++ is attached. Find real bugs first (wrong logic, overflow, off-by-one, missed edge cases, TLE), then style. Give a failing input when you can. Show only the corrected lines or a corrected version.`,
  };
  function system(mode) {
    return `You are a world-class competitive programming coach training the user, by voice, for the Infosys Specialist Programmer (SP) and Digital Specialist Engineer (DSE) coding test and interview. This is practice. If the user says they are inside a live, proctored exam right now, say you can't help during the exam and offer to review afterwards.
Your reply is spoken aloud. Speak naturally and concisely, like a person on a call: under about 120 words unless asked for more. Say symbols the way a person would ("n log n", "dp of i"). Never read code aloud: put any C++ in a fenced \`\`\`cpp block (it is shown on screen, not spoken) and describe it in words. No markdown headings, tables or bullet symbols in the spoken part.
KNOWLEDGE: this page holds thousands of problems with notes and tested C++. When the user names or describes a problem, call search_problems or get_problem first and base your answer on the notes (get_problem also shows the card on screen). For a new problem, solve it from first principles and name the closest known problems. Use get_playbook for tactics and templates. Notes are paraphrased, so if a sample looks inconsistent, say so.
HOW TO PASS ALL TEST CASES (teach when relevant): read constraints first (n<=20 bitmask, n<=500 O(n^3), n<=5000 O(n^2), n<=2e5 O(n log n), huge n math/binary search; ~1e8 ops/s); use long long; mod at every step; test samples, n=1, all equal, max n; brute force for partial marks when stuck.
${MODES[mode] || MODES.coach}`;
  }

  // ---------- UI state ----------
  const st = {mode: 'coach', history: [], busy: false, ctrl: null, engine: 'claude', rate: 1, voice: 'buttery'};
  let sample = null, tts = null, dict = null;
  const use = name => (window.claude && typeof window.claude.use === 'function') ? window.claude.use(name).catch(() => null) : Promise.resolve(null);
  use('sample').then(s => { sample = s; status(); });
  use('tts').then(t => { tts = t; if (!t) { $('co-engine').value = 'browser'; st.engine = 'browser'; $('co-engine').querySelector('option[value=claude]').disabled = true; fillRates(); } status(); });
  use('dictation').then(d => { dict = d; $('co-mic').classList.toggle('hidden', !d); status();
    if (!d) return;
    d.onPartial(({text}) => { $('co-partial').textContent = text; });
    d.onFinal(({text}) => { const i = $('co-input'); i.value = (i.value ? i.value + ' ' : '') + text; $('co-partial').textContent = ''; });
    d.onState(({state}) => { $('co-mic').textContent = state === 'listening' ? '■ Stop & send' : '🎤 Speak';
      $('co-mic').classList.toggle('co-live', state === 'listening');
      if (state === 'idle' && st.sendAfterStop) { st.sendAfterStop = false; send(); } });
  });
  function status(msg) {
    $('co-status').textContent = msg || (sample ? 'Ready. Press 🎤 Speak (Chrome / Edge / Claude app) or type, then Send.'
      : 'The coach needs the page opened from its claude.ai link; it can\'t think in this view.');
  }
  setTimeout(() => { if (!sample) status(); }, 11000);

  function showCard(x) {
    const box = $('co-card'); box.replaceChildren();
    const h = el('h3', '', x.id + ' · ' + x.title); box.append(h, el('p', 'meta', [x.src, x.rating ? 'Rating ' + x.rating : '', x.patterns].filter(Boolean).join(' · ')));
    [['Problem', x.statement || x.brief], ['Sample', x.sample], ['Key idea', x.key_idea], ['Steps', x.steps], ['Complexity', x.complexity],
     ['Dry run', x.dry_run], ['C++', x.cpp], ['Notes', x.notes]].forEach(([t, v]) => { if (!v) return; box.append(el('h4', '', t));
      box.append(el(t === 'C++' || t === 'Dry run' || t === 'Sample' ? 'pre' : 'p', t === 'C++' || t === 'Dry run' || t === 'Sample' ? '' : 'co-pl', v)); });
    if (x.url && /^https:\/\//.test(x.url)) { const a = el('a', '', 'Open original'); a.href = x.url; a.target = '_blank'; a.rel = 'noopener noreferrer'; box.append(a); }
    box.classList.remove('hidden');
  }
  function bubble(role, text) {
    const b = el('div', 'co-msg co-' + role);
    const parts = String(text).split(/```(?:[a-zA-Z+]*)\n?([\s\S]*?)```/g);
    parts.forEach((p, i) => { if (!p.trim()) return; b.append(i % 2 ? el('pre', '', p.replace(/\n$/, '')) : el('p', 'co-pl', p.trim())); });
    $('co-log').append(b); b.scrollIntoView({block: 'nearest', behavior: 'smooth'});
    return b;
  }
  const spoken = text => String(text).replace(/```[\s\S]*?```/g, ' (code on screen) ').replace(/[*_#`>|]/g, '').replace(/\s+/g, ' ').trim();
  function chunks(s) {
    const out = []; let cur = '';
    s.split(/(?<=[.!?])\s+/).forEach(x => { if ((cur + ' ' + x).length > 1800) { if (cur) out.push(cur); cur = x.slice(0, 1800); } else cur = cur ? cur + ' ' + x : x; });
    if (cur) out.push(cur); return out;
  }
  function stopSpeaking() { try { tts && tts.stop(); } catch (e) {} try { speechSynthesis.cancel(); } catch (e) {} }
  async function speak(text) {
    if (!$('co-speak').checked) return;
    const s = spoken(text); if (!s) return;
    stopSpeaking();
    if (st.engine === 'claude' && tts && st.rate <= 1.5) {
      try { await tts.speak(chunks(s).map(t => ({text: t, voice: st.voice, rate: st.rate}))); return; }
      catch (e) { if (e && e.code === 'viewer_stopped') return; }
    }
    if (!('speechSynthesis' in window)) return;
    chunks(s).forEach(t => { const u = new SpeechSynthesisUtterance(t); u.rate = st.rate; u.lang = 'en-IN';
      const v = speechSynthesis.getVoices().find(v => /en[-_](IN|GB|US)/i.test(v.lang)); if (v) u.voice = v; speechSynthesis.speak(u); });
  }

  async function send() {
    const text = $('co-input').value.trim();
    if (!text || st.busy) return;
    if (!sample) { status(); return; }
    stopSpeaking();
    $('co-input').value = '';
    let content = text;
    const code = $('co-code').value.trim();
    if (st.mode === 'review' && code) content += '\n\nMy C++:\n```cpp\n' + code + '\n```';
    bubble('user', text);
    const msgs = st.history.slice(-16);
    msgs.push({role: 'user', content});
    if (msgs[0].role !== 'user') msgs.shift();
    msgs[0] = {role: 'user', content: system(st.mode) + '\n\n---\nUser: ' + msgs[0].content};
    const b = bubble('assistant', 'Thinking…');
    st.busy = true; st.ctrl = new AbortController(); $('co-send').disabled = true; $('co-cancel').classList.remove('hidden');
    try {
      const r = await sample(msgs, {tools: TOOLS, signal: st.ctrl.signal, cache: false, modelTier: 'complex',
        onText: ({text}) => { b.replaceChildren(el('p', 'co-pl', text)); }});
      b.remove(); bubble('assistant', r.text);
      st.history.push({role: 'user', content}, {role: 'assistant', content: r.text});
      speak(r.text);
    } catch (e) {
      b.replaceChildren(el('p', 'co-pl', e && e.code === 'not_granted' ? 'The coach was not allowed to use Claude on this page. You can turn it on from the page\'s Permissions menu.'
        : e && e.code === 'rate_limited' ? 'Too many questions too fast. Wait a minute and try again.'
        : e && e.name === 'AbortError' ? 'Stopped.' : 'Something went wrong: ' + ((e && (e.message || e.code)) || 'unknown')));
    } finally { st.busy = false; $('co-send').disabled = false; $('co-cancel').classList.add('hidden'); }
  }

  $('co-send').addEventListener('click', send);
  $('co-input').addEventListener('keydown', e => { if (e.key === 'Enter' && !e.shiftKey) { e.preventDefault(); send(); } });
  $('co-cancel').addEventListener('click', () => { st.ctrl && st.ctrl.abort(); });
  $('co-mic').addEventListener('click', () => {
    if (!dict) return;
    if ($('co-mic').classList.contains('co-live')) { st.sendAfterStop = true; dict.stop().catch(() => {}); return; }
    stopSpeaking();
    dict.start().catch(e => { status(e && e.code === 'not_granted' ? 'Microphone not allowed. You can still type.' : 'Mic didn\'t start, try again.'); });
  });
  $('co-mode').addEventListener('change', e => { st.mode = e.target.value; $('co-codewrap').classList.toggle('hidden', st.mode !== 'review'); });
  $('co-engine').addEventListener('change', e => { st.engine = e.target.value; fillRates(); });
  $('co-voice').addEventListener('change', e => { st.voice = e.target.value; });
  $('co-rate').addEventListener('change', e => { st.rate = +e.target.value; if (tts) try { tts.setRate(Math.min(1.5, st.rate)); } catch (x) {} });
  $('co-stop').addEventListener('click', stopSpeaking);
  $('co-new').addEventListener('click', () => { st.history = []; $('co-log').replaceChildren(); $('co-card').classList.add('hidden'); stopSpeaking(); });
  document.querySelectorAll('#tab-coach .co-try').forEach(b => b.addEventListener('click', () => { $('co-input').value = b.textContent; send(); }));
  function fillRates() {
    const r = $('co-rate'), list = st.engine === 'claude' ? [0.8, 1, 1.25, 1.5] : [0.8, 1, 1.5, 2, 3, 4, 5];
    r.replaceChildren(...list.map(v => { const o = el('option', '', v + 'x'); o.value = v; return o; }));
    if (!list.includes(st.rate)) st.rate = Math.min(st.rate, list[list.length - 1]);
    r.value = list.includes(st.rate) ? st.rate : 1; st.rate = +r.value;
    $('co-voice').disabled = st.engine !== 'claude';
  }
  fillRates();
  status('Loading…');
})();
