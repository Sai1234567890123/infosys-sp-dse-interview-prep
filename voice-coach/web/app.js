// Infosys voice coach: browser side.
(function () {
  'use strict';
  const $ = (s) => document.querySelector(s);
  const store = {
    get(k, d) { try { return localStorage.getItem('vc-' + k) ?? d; } catch (e) { return d; } },
    set(k, v) { try { localStorage.setItem('vc-' + k, v); } catch (e) {} },
  };
  let info = { labels: {}, models: [] };
  let ws = null, ctxIn = null, ctxOut = null, mic = null, micNode = null, player = null, audioBusy = null;
  let speed = parseFloat(store.get('speed', '1')) || 1;
  let resumeHandle = null, wantLive = false, wsFatal = false, liveReady = false, retries1011 = 0, coachLine = null, youLine = null, focusId = null;
  let iv = null; // the mock interview in progress: {id, minutes, n, started, notes:Set, timer}

  // ---------- setup
  $('#pass').value = store.get('pass', '');
  $('#mode').value = store.get('mode', 'coach');
  $('#lang').value = store.get('lang', 'en') || 'en';
  $('#lang').addEventListener('change', () => { store.set('lang', $('#lang').value); if (wantLive) restart(); });
  $('#pass').addEventListener('change', () => store.set('pass', $('#pass').value));
  $('#mode').addEventListener('change', () => { store.set('mode', $('#mode').value); if (wantLive) restart(); });
  document.querySelectorAll('.speed button').forEach((b) => {
    b.classList.toggle('on', parseFloat(b.dataset.speed) === speed);
    b.addEventListener('click', () => {
      speed = parseFloat(b.dataset.speed);
      store.set('speed', String(speed));
      document.querySelectorAll('.speed button').forEach((x) => x.classList.toggle('on', x === b));
      if (player) player.port.postMessage({ speed });
    });
  });

  fetch('/api/info').then((r) => r.json()).then((d) => {
    info = d;
    $('#kbinfo').textContent = `· ${d.total.toLocaleString()} problems · built ${d.built}`;
    const sel = $('#model');
    const liveOpts = d.models.length ? d.models : [d.model];
    liveOpts.forEach((m) => {
      const o = document.createElement('option');
      o.value = m; o.textContent = m.includes('extended') ? m + ' (deeper, slower)' : m;
      sel.appendChild(o);
    });
    const savedModel = store.get('model', '');
    sel.value = liveOpts.includes(savedModel) ? savedModel : (sel.options[0] && sel.options[0].value);
    sel.addEventListener('change', () => { store.set('model', sel.value); if (wantLive) restart(); });
    $('#ivEngine').value = store.get('engine', 'livekit');
    if (!iv) setKind(kind);
    Object.entries(d.counts).forEach(([k, v]) => {
      const o = document.createElement('option'); o.value = k; o.textContent = `${d.labels[k] || k} (${v})`;
      $('#src').appendChild(o);
    });
  }).catch(() => status('Server not reachable', 'err'));

  function status(t, cls) { const s = $('#status'); s.textContent = t; s.className = 'pill ' + (cls || ''); }
  function line(who, text) {
    const d = document.createElement('div');
    d.className = 'msg ' + who; d.textContent = text;
    $('#log').appendChild(d); $('#log').scrollTop = 1e9; return d;
  }

  // ---------- audio
  async function startAudio() {
    if (audioBusy) return audioBusy;
    audioBusy = (async () => {
      if (!player) {
        const c = new AudioContext({ sampleRate: 24000 });
        try {
          await c.resume();
          await c.audioWorklet.addModule('/static/worklets.js');
          const p = new AudioWorkletNode(c, 'player');
          p.connect(c.destination);
          p.port.postMessage({ speed });
          p.port.onmessage = (e) => { if ('playing' in e.data) status(e.data.playing ? 'Coach speaking' : 'Listening', 'live'); };
          ctxOut = c;
          player = p;
        } catch (err) {
          c.close().catch(() => {});
          throw err;
        }
      } else {
        await ctxOut.resume();
      }
      if (!micNode) {
        const dev = $('#ckMicSel') && $('#ckMicSel').value;
        const stream = await navigator.mediaDevices.getUserMedia({ audio: { echoCancellation: true, noiseSuppression: true, autoGainControl: true, channelCount: 1, ...(dev ? { deviceId: { exact: dev } } : {}) } });
        const c = new AudioContext();
        try {
          await c.resume();
          await c.audioWorklet.addModule('/static/worklets.js');
          const node = new AudioWorkletNode(c, 'mic-capture');
          c.createMediaStreamSource(stream).connect(node);
          node.port.onmessage = (e) => {
            if (e.data instanceof ArrayBuffer) { if (liveReady && ws && ws.readyState === 1) ws.send(e.data); }  // no audio until Gemini is ready
            else if ('level' in e.data) {
              const w = Math.min(100, e.data.level * 300) + '%';
              $('#level').style.width = w; $('#ckLevel').style.width = w;
              if (!heardMic && e.data.level > 0.02 && !$('#ivCheck').hidden) { heardMic = true; $('#ckMic').textContent = 'Working'; $('#ckMic').className = 'small ok'; }
            }
          };
          mic = stream;
          ctxIn = c;
          micNode = node;
        } catch (err) {
          stream.getTracks().forEach((t) => t.stop());
          c.close().catch(() => {});
          throw err;
        }
      } else {
        await ctxIn.resume();
      }
      setMicOn(!$('#ptt').checked);
    })();
    try { return await audioBusy; } finally { audioBusy = null; }
  }
  function setMicOn(on) { if (micNode) micNode.port.postMessage({ on }); }
  function stopAudio() {
    if (mic) mic.getTracks().forEach((t) => t.stop());
    if (ctxIn) ctxIn.close();
    mic = null; ctxIn = null; micNode = null;
    if (player) player.port.postMessage({ clear: true });
    $('#level').style.width = '0';
  }

  // push to talk
  $('#ptt').addEventListener('change', () => setMicOn(!$('#ptt').checked));
  const typing = (e) => /INPUT|TEXTAREA|SELECT/.test(e.target.tagName);
  window.addEventListener('keydown', (e) => { if (e.code === 'Space' && $('#ptt').checked && !typing(e)) { e.preventDefault(); if (!e.repeat) setMicOn(true); } });
  window.addEventListener('keyup', (e) => {
    if (e.code === 'Space' && $('#ptt').checked && !typing(e)) { setMicOn(false); if (ws && ws.readyState === 1) ws.send(JSON.stringify({ type: 'audio_end' })); }
  });

  // ---------- connection
  function connect() {
    const proto = location.protocol === 'https:' ? 'wss' : 'ws';
    wsFatal = false; liveReady = false;
    ws = new WebSocket(`${proto}://${location.host}/ws`);
    ws.binaryType = 'arraybuffer';
    status('Connecting…');
    ws.onopen = () => ws.send(JSON.stringify({
      passcode: $('#pass').value, mode: $('#mode').value, lang: $('#lang').value, speed: String(speed),
      model: $('#model').value, resume: resumeHandle, focus: iv ? null : focusId, interview: iv ? iv.id : null,
    }));
    ws.onmessage = (e) => {
      if (e.data instanceof ArrayBuffer) { if (player) player.port.postMessage(e.data, [e.data]); return; }
      const m = JSON.parse(e.data);
      switch (m.type) {
        case 'ready': wsFatal = false; liveReady = true; retries1011 = 0; status('Listening', 'live');
          line('sys', m.interview ? `Interview connected (${m.model}). The interviewer will start; answer out loud.`
            : `Connected to ${m.model}${m.neon ? ' with ' + m.neon + ' for deep answers' : ''}. Say hi, or ask about a problem.`);
          if (m.interview && iv && !iv.started) startClock(); break;
        case 'interview_over': line('sys', 'The interviewer ended the interview. Writing your report…'); setTimeout(() => iv && finishInterview(), 5000); break;
        case 'transcript':
          if (m.who === 'you') { coachLine = null; youLine = youLine || line('you', ''); youLine.textContent += m.text; }
          else { youLine = null; coachLine = coachLine || line('coach', ''); coachLine.textContent += m.text; }
          $('#log').scrollTop = 1e9; break;
        case 'turn_complete': coachLine = null; youLine = null; if (player) player.port.postMessage({ flush: true }); break;
        case 'interrupted': coachLine = null; if (player) player.port.postMessage({ clear: true }); break;
        case 'tool': line('sys', toolText(m)); break;
        case 'cards': m.items.forEach((c) => showCard(c, c.focus)); break;
        case 'neon': showNeon(m); break;
        case 'resume_handle': resumeHandle = m.handle; break;
        case 'go_away': line('sys', 'Session is about to roll over; reconnecting…'); break;
        case 'retry': line('sys', m.text); break;
        case 'error': if (m.fatal) wsFatal = true; line('err', m.text); status('Error', 'err'); break;
      }
    };
    ws.onclose = (e) => {
      liveReady = false;
      ws = null;
      if (e.code === 4001) { wantLive = false; setGo(false); stopAudio(); status('Wrong passcode', 'err'); }
      else if (wantLive && e.code === 4011 && retries1011 < 3) { retries1011 += 1; status('Reconnecting…'); setTimeout(() => wantLive && connect(), 1500 * retries1011); }
      else if (wantLive && (wsFatal || e.code === 4002 || e.code === 4011)) { wantLive = false; setGo(false); stopAudio(); status('Error', 'err'); }
      else if (wantLive) { status('Reconnecting…'); setTimeout(() => wantLive && connect(), 800); }
      else status('Not connected');
    };
  }
  function toolText(m) {
    const a = m.args || {};
    return ({
      search_problems: `Searching: ${a.query || ''}`, get_problem: `Opening ${a.id || ''}`,
      show_on_screen: `Showing ${a.id || ''}`, get_playbook: `Playbook: ${a.topic || ''}`,
      ask_neon: 'Asking Gemini Neon to think it through…',
      show_question: `Question on screen: ${a.id || ''}`, next_question: 'Next question', record_hint: 'Hint given', end_interview: 'Interview finished',
    })[m.name] || m.name;
  }
  function restart() { resumeHandle = null; if (ws) ws.close(); }
  function setGo(on) { const b = $('#go'); b.textContent = on ? 'Stop' : 'Start talking'; b.classList.toggle('stop', on); }

  $('#go').addEventListener('click', async () => {
    if (iv) { line('err', 'An interview is running. Use "End interview" to finish it.'); return; }
    if (wantLive) { wantLive = false; setGo(false); if (ws) ws.close(); stopAudio(); status('Not connected'); return; }
    if (!$('#pass').value) { $('#pass').focus(); line('err', 'Enter the passcode first.'); return; }
    try { await startAudio(); } catch (err) { line('err', 'Microphone blocked: ' + err.message); return; }
    wantLive = true; resumeHandle = null; setGo(true); connect();
  });

  function sendJSON(o) {
    if (ws && ws.readyState === 1) { ws.send(JSON.stringify(o)); return true; }
    line('err', 'Press "Start talking" first.'); return false;
  }
  $('#ask').addEventListener('submit', (e) => {
    e.preventDefault();
    const t = $('#askText').value.trim(); if (!t) return;
    if (sendJSON({ type: 'text', text: t })) { line('you', t); youLine = null; $('#askText').value = ''; }
  });
  $('#sendCode').addEventListener('click', () => {
    const c = $('#code').value.trim(); if (!c) return;
    if (sendJSON({ type: 'code', text: c, note: $('#codeNote').value })) line('you', iv ? '(sent my code to the interviewer)' : '(sent my code for review)');
  });

  $('#checkBtn').addEventListener('click', async () => {
    const out = $('#checkOut'); out.textContent = 'Checking (up to a minute)…';
    const r = await fetch('/api/check', { headers: headers() });
    if (!r.ok) { out.textContent = r.status === 401 ? 'Enter the passcode first.' : 'Check failed: ' + r.status; return; }
    const d = await r.json();
    out.textContent = '';
    line('sys', `Model check (${d.backend}):\n` + d.results.map((x) => `${x.ok ? 'OK ' : 'NO '} ${x.model}: ${x.detail}`).join('\n'));
  });

  // ---------- interviews, following Harkirat Singh's AI interviewer:
  // drop resume -> roast / improve / AI interview -> mic + camera check -> live interview -> feedback.
  // The Infosys DSA mock uses the same setup -> check -> live -> report flow.
  const fmt = (sec) => `${Math.floor(sec / 60)}:${String(Math.max(0, Math.floor(sec % 60))).padStart(2, '0')}`;
  let kind = store.get('ivkind', 'resume'), resume = null, pending = null, cam = null, heardMic = false;
  function setKind(k) {
    kind = k; store.set('ivkind', k);
    document.querySelectorAll('.ivtabs button').forEach((b) => b.classList.toggle('on', b.dataset.kind === k));
    document.querySelectorAll('.dsa-only').forEach((x) => { x.hidden = k !== 'dsa'; });
    document.querySelectorAll('.res-only').forEach((x) => { x.hidden = k !== 'resume' || (x.classList.contains('lk-only') && !info.livekit); });
    $('#ivN').replaceChildren(...[1, 2, 3].map((n) => { const o = document.createElement('option'); o.textContent = n; o.selected = n === 2; return o; }));
    const lengths = k === 'resume' ? [[15, '15 min · 5 questions'], [30, '30 min · 8 questions'], [45, '45 min · 12 questions']]
      : [[15, '15 min'], [20, '20 min'], [30, '30 min'], [45, '45 min'], [60, '60 min']];
    $('#ivMin').replaceChildren(...lengths.map(([v, t]) => { const o = document.createElement('option'); o.value = v; o.textContent = t; o.selected = v === 30; return o; }));
    $('#ivCheck').hidden = true;
    $('#resumeBox').hidden = k !== 'resume';
    $('#ivSetup').hidden = k === 'resume';
  }
  document.querySelectorAll('.ivtabs button').forEach((b) => b.addEventListener('click', () => { if (!iv) setKind(b.dataset.kind); }));

  // resume upload (the file goes to the server's private bucket; text is extracted there)
  function needPass(msgEl) { if ($('#pass').value) return true; $('#pass').focus(); msgEl.textContent = 'Enter the passcode first.'; return false; }
  async function uploadResume(body, type, name) {
    if (!needPass($('#resMsg'))) return;
    $('#resMsg').textContent = 'Uploading and reading your resume…';
    const r = await fetch('/api/resumes', { method: 'POST', headers: { ...headers(), 'Content-Type': type || 'application/pdf', 'X-Filename': encodeURIComponent(name || 'resume') }, body });
    if (!r.ok) { $('#resMsg').textContent = r.status === 401 ? 'Wrong passcode.' : await errText(r); return; }
    setResume(await r.json());
    $('#resMsg').textContent = '';
  }
  async function errText(r) { try { const j = await r.json(); return j.detail || r.status; } catch (e) { return 'Error ' + r.status; } }
  function setResume(d) {
    resume = d; store.set('resume', d ? d.id : '');
    $('#resLoaded').hidden = !d; $('#drop').hidden = !!d; $('#resPasteWrap').hidden = !!d;
    if (d) $('#resName').textContent = `${decodeURIComponent(d.filename)} · ${d.chars.toLocaleString()} characters read`;
  }
  $('#resFile').addEventListener('change', () => { const f = $('#resFile').files[0]; if (f) uploadResume(f, f.type || 'application/pdf', f.name); $('#resFile').value = ''; });
  const drop = $('#drop');
  drop.addEventListener('keydown', (e) => { if (e.key === 'Enter' || e.key === ' ') { e.preventDefault(); $('#resFile').click(); } });
  ['dragenter', 'dragover'].forEach((t) => drop.addEventListener(t, (e) => { e.preventDefault(); drop.classList.add('over'); }));
  ['dragleave', 'drop'].forEach((t) => drop.addEventListener(t, (e) => { e.preventDefault(); drop.classList.remove('over'); }));
  drop.addEventListener('drop', (e) => { const f = e.dataTransfer.files[0]; if (f) uploadResume(f, f.type || 'application/pdf', f.name); });
  $('#resPaste').addEventListener('click', () => { const t = $('#resText').value.trim(); if (t) uploadResume(t, 'text/plain; charset=utf-8', 'pasted resume'); });
  $('#resReplace').addEventListener('click', () => setResume(null));
  $('#resRemove').addEventListener('click', async () => {
    if (!resume) return;
    await fetch(`/api/resumes/${resume.id}`, { method: 'DELETE', headers: headers() });
    setResume(null); $('#ivResult').replaceChildren(); $('#resMsg').textContent = 'Deleted from the server.';
  });
  (async () => {  // reopen the last resume
    const rid = store.get('resume', '');
    if (!rid || !$('#pass').value) return;
    const r = await fetch(`/api/resumes/${rid}`, { headers: headers() });
    if (r.ok) setResume(await r.json()); else store.set('resume', '');
  })();

  // loading screen that shows real words from the resume (as in Honu)
  function loading(box, msg) {
    const wrap = el('div', 'panel loading'); const m = el('div', null, msg); const t = el('div', 'terms');
    wrap.append(m, t); box.replaceChildren(wrap);
    const terms = (resume && resume.terms) || [];
    let i = 0;
    const tick = () => { if (!wrap.isConnected) return clearInterval(timer); if (terms.length) t.textContent = `Reading: ${terms[i++ % terms.length]}`; };
    const timer = setInterval(tick, 900); tick();
    return wrap;
  }
  async function resumeAction(action) {
    if (!resume) return;
    const box = $('#ivResult');
    const wrap = loading(box, action === 'roast' ? 'Roasting your resume…' : 'Writing suggestions you can accept or skip… (up to a minute)');
    const r = await fetch(`/api/resumes/${resume.id}/${action}`, { method: 'POST', headers: headers() });
    if (!r.ok) {
      wrap.replaceChildren(el('div', 'err', 'Failed: ' + await errText(r)));
      const b = el('button', null, 'Try again'); b.type = 'button'; b.addEventListener('click', () => resumeAction(action)); wrap.appendChild(b); return;
    }
    const d = await r.json();
    (action === 'roast' ? renderRoast : renderImprove)(d);
  }
  $('#resRoast').addEventListener('click', () => resumeAction('roast'));
  $('#resImprove').addEventListener('click', () => resumeAction('improve'));
  $('#resInterview').addEventListener('click', () => { $('#resumeBox').hidden = true; $('#ivSetup').hidden = false; });

  const TONES = [['mild', 'Mild'], ['spicy', 'Spicy'], ['scorched', 'Scorched']];
  function renderRoast(d) {
    const box = el('article', 'panel report roast');
    box.appendChild(el('h2', null, 'Resume roast'));
    let tone = store.get('tone', 'spicy');
    const seg = el('div', 'seg'); seg.setAttribute('role', 'radiogroup'); seg.setAttribute('aria-label', 'Roast tone');
    const sc = el('div', 'score'); const verdict = el('span', 'verdict');
    sc.append(el('span', 'big', `${d.score}/10`), verdict);
    const ul = el('ol', 'burns');
    function draw() {
      seg.querySelectorAll('button').forEach((b) => b.classList.toggle('on', b.dataset.t === tone));
      verdict.textContent = d.verdicts[tone];
      ul.replaceChildren(...d.burns.map((x) => {
        const li = el('li');
        li.append(el('div', 'small muted', `${x.section} · line ${x.line}`), el('blockquote', 'quote', x.quote),
          el('div', 'burn', x.burns[tone]), el('div', 'fix', 'Fix: ' + x.fix));
        return li;
      }));
    }
    TONES.forEach(([k, label]) => { const b = el('button', null, label); b.type = 'button'; b.dataset.t = k; b.addEventListener('click', () => { tone = k; store.set('tone', k); draw(); }); seg.appendChild(b); });
    box.append(seg, sc, ul);
    if (d.good && d.good.length) { box.appendChild(el('h3', null, 'What is actually good')); const g = el('ul'); d.good.forEach((x) => g.appendChild(el('li', null, x))); box.appendChild(g); }
    const b = el('button', 'primary', 'Now improve it'); b.type = 'button'; b.addEventListener('click', () => resumeAction('improve')); box.appendChild(b);
    draw();
    $('#ivResult').replaceChildren(box);
  }

  // ---- improve: accept / skip / undo, side-by-side preview with the edit highlighted, three layouts, PDF export
  const LAYOUTS = [['modern', 'Modern'], ['classic', 'Classic'], ['compact', 'Compact']];
  const SECTION_RE = /^(professional summary|summary|profile|career objective|objective|work experience|professional experience|experience|employment history|internships?|education|technical skills|skills|projects|academic projects|personal projects|certifications|achievements|awards|publications|positions of responsibility|extra-?curricular activities|volunteering|languages|interests|coding profiles)\b:?/i;
  function compose(text, sugg, accepted) {
    // apply accepted rewrites in order of position; every "before" is unique and they never overlap
    const edits = sugg.map((x, i) => ({ ...x, i })).filter((x) => accepted.has(x.i)).sort((a, b) => a.offset - b.offset);
    let out = '', cur = 0; const spans = [];
    for (const x of edits) {
      if (x.offset < cur) continue;
      out += text.slice(cur, x.offset);
      spans.push({ i: x.i, start: out.length, end: out.length + x.after.length });
      out += x.after; cur = x.offset + x.before.length;
    }
    return { text: out + text.slice(cur), spans };
  }
  function resumeHtml(text, spans, focus) {
    // escape, wrap accepted edits in <mark>, then lay out lines as name / section headings / text
    const esc = (t) => t.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
    let marked = '', cur = 0;
    for (const sp of spans) {
      marked += esc(text.slice(cur, sp.start)) + `\u0001${sp.i}\u0002` + esc(text.slice(sp.start, sp.end)) + '\u0003';
      cur = sp.end;
    }
    marked += esc(text.slice(cur));
    const lines = marked.split('\n');
    const html = lines.map((raw, n) => {
      const l = raw.trim();
      const plain = l.replace(/\u0001\d+\u0002|\u0003/g, '');
      if (!plain) return '<div class="gap"></div>';
      const fixed = l.replace(/\u0001(\d+)\u0002/g, (_m, i) => `<mark data-i="${i}"${+i === focus ? ' class="focus"' : ''}>`).replace(/\u0003/g, '</mark>');
      if (n === 0 && plain.length < 60 && plain.split(/\s+/).length <= 6) return `<h1>${fixed}</h1>`;
      if (SECTION_RE.test(plain) && plain.length < 40) return `<h2>${fixed}</h2>`;
      if (/^[•\-*▪●◦]\s*/.test(plain)) return `<li>${fixed.replace(/^[•\-*▪●◦]\s*/, '')}</li>`;
      return `<p>${fixed}</p>`;
    }).join('');
    return html.replace(/(<li>.*?<\/li>)+/g, (m) => `<ul>${m}</ul>`);
  }
  function renderImprove(d) {
    const key = 'vc-improve-' + resume.id, text = resume.text;
    let saved = {}; try { saved = JSON.parse(sessionStorage.getItem(key)) || {}; } catch (e) { /* first visit */ }
    const status = saved.status || {};  // i -> 'accepted' | 'skipped'
    let layout = saved.layout || 'modern', focus = -1;
    const persist = () => { try { sessionStorage.setItem(key, JSON.stringify({ status, layout })); } catch (e) { /* private mode */ } };
    const box = el('article', 'panel report improve');
    box.appendChild(el('h2', null, 'Improve your resume'));
    box.appendChild(el('div', 'muted small', 'Accept or skip each rewrite. Replace [placeholders] with your real numbers before you send it.'));
    const grid = el('div', 'improve-grid'); const list = el('div', 'sugglist'); const side = el('div', 'previewside');
    const segL = el('div', 'seg'); const sheet = el('div', 'sheet');
    side.append(segL, sheet); grid.append(list, side); box.appendChild(grid);
    const accepted = () => new Set(Object.keys(status).filter((k) => status[k] === 'accepted').map(Number));
    function draw() {
      list.replaceChildren(...d.suggestions.map((x, i) => {
        const card = el('div', 'sugg ' + (status[i] || '')); card.dataset.i = i;
        card.append(el('div', 'small muted', x.section), el('div', 'before', x.before), el('div', 'after', x.after), el('div', 'why', x.why));
        const row = el('div', 'row');
        const btn = (label, fn) => { const b = el('button', null, label); b.type = 'button'; b.addEventListener('click', (e) => { e.stopPropagation(); fn(); }); row.appendChild(b); };
        if (status[i] === 'accepted') btn('Undo accept', () => { delete status[i]; persist(); draw(); });
        else if (status[i] === 'skipped') btn('Undo skip', () => { delete status[i]; persist(); draw(); });
        else { btn('Accept', () => { status[i] = 'accepted'; focus = i; persist(); draw(); }); btn('Skip', () => { status[i] = 'skipped'; persist(); draw(); }); }
        card.appendChild(row);
        card.addEventListener('click', () => { focus = i; draw(); });
        return card;
      }));
      if (!d.suggestions.length) list.appendChild(el('p', 'muted', 'No rewrites this time: the wording already holds up.'));
      if (d.missing && d.missing.length) { const h = el('h3', null, 'Add these yourself'); const ul = el('ul'); d.missing.forEach((x) => ul.appendChild(el('li', null, x))); list.append(h, ul); }
      segL.querySelectorAll('button').forEach((b) => b.classList.toggle('on', b.dataset.l === layout));
      const acc = accepted();
      // "trying" a suggestion that isn't accepted yet: preview it highlighted without saving
      if (focus >= 0 && !acc.has(focus) && status[focus] !== 'skipped') acc.add(focus);
      const c = compose(text, d.suggestions, acc);
      sheet.className = 'sheet layout-' + layout;
      sheet.innerHTML = resumeHtml(c.text, c.spans, focus);
      const f = sheet.querySelector('mark.focus'); if (f) f.scrollIntoView({ block: 'nearest', behavior: 'smooth' });
    }
    LAYOUTS.forEach(([k, label]) => { const b = el('button', null, label); b.type = 'button'; b.dataset.l = k; b.addEventListener('click', () => { layout = k; persist(); draw(); }); segL.appendChild(b); });
    const ex = el('div', 'export');
    const mk = (t, f) => { const b = el('button', null, t); b.type = 'button'; b.addEventListener('click', f); ex.appendChild(b); };
    const finalText = () => compose(text, d.suggestions, accepted());
    mk('Download PDF', () => { const c = finalText(); printResume(resumeHtml(c.text, [], -1), layout); });
    mk('Download text', () => { const a = document.createElement('a'); a.href = URL.createObjectURL(new Blob([finalText().text], { type: 'text/plain' })); a.download = 'resume.txt'; a.click(); setTimeout(() => URL.revokeObjectURL(a.href), 1000); });
    side.appendChild(ex);
    draw();
    $('#ivResult').replaceChildren(box);
  }
  const LAYOUT_CSS = {
    modern: 'body{font:10.5pt/1.45 Arial,Helvetica,sans-serif}h1{font-size:21pt;margin:0 0 2px;border-top:4px solid #258678;padding-top:8px}h2{font-size:11pt;color:#258678;text-transform:uppercase;letter-spacing:.06em;margin:12px 0 4px}',
    classic: 'body{font:11pt/1.45 Georgia,"Times New Roman",serif}h1{font-size:20pt;text-align:center;margin:0 0 4px}h2{font-size:11.5pt;text-transform:uppercase;border-bottom:1px solid #a6a39a;margin:14px 0 6px}',
    compact: 'body{font:9.5pt/1.3 Arial,Helvetica,sans-serif}h1{font-size:16pt;margin:0}h2{font-size:10pt;text-transform:uppercase;margin:8px 0 2px}p,li{margin:1px 0}',
  };
  function printResume(html, layout) {
    const w = window.open('', '_blank');
    if (!w) { line('err', 'Allow pop-ups to save the PDF, or use the text download.'); return; }
    w.document.write(`<!doctype html><title>Resume</title><style>body{max-width:760px;margin:24px auto;color:#111}ul{margin:2px 0 6px;padding-left:18px}p{margin:2px 0}.gap{height:6px}mark{background:none}@page{margin:14mm}${LAYOUT_CSS[layout] || LAYOUT_CSS.modern}</style>${html}`);
    w.document.close(); w.focus(); setTimeout(() => w.print(), 300);
  }

  // setup -> (questions are planned in the background) -> mic/camera check -> join
  $('#ivSetup').addEventListener('submit', async (e) => {
    e.preventDefault();
    if (!needPass($('#ivMsg'))) return;
    if (wantLive) { wantLive = false; setGo(false); if (ws) ws.close(); }
    const body = {
      kind, resume_id: resume ? resume.id : null, track: $('#ivTrack').value, level: $('#ivLevel').value, questions: +$('#ivN').value,
      minutes: +$('#ivMin').value, style: $('#ivStyle').value, topics: $('#ivTopics').value.split(',').map((x) => x.trim()).filter(Boolean), about: $('#ivAbout').value, lang: $('#lang').value,
    };
    pending = fetch('/api/interviews', { method: 'POST', headers: { ...headers(), 'Content-Type': 'application/json' }, body: JSON.stringify(body) })
      .then(async (r) => (r.ok ? r.json() : Promise.reject(new Error(r.status === 401 ? 'Wrong passcode.' : await errText(r)))));
    pending.catch(() => {});
    $('#ivSetup').hidden = true; $('#ivCheck').hidden = false; $('#ivMsg').textContent = '';
    $('#ivPrep').textContent = kind === 'resume' ? 'Writing questions from your resume…' : 'Picking your questions…';
    pending.then(() => { $('#ivPrep').textContent = 'Your questions are ready.'; }, (err) => { $('#ivPrep').textContent = 'Could not prepare: ' + err.message; });
    heardMic = false; $('#ckMic').textContent = 'say something…'; $('#ckMic').className = 'small muted';
    try { await startAudio(); setMicOn(true); await listMics(); } catch (err) { $('#ckMic').textContent = 'Microphone blocked: ' + err.message; $('#ckMic').className = 'small err'; }
  });
  async function listMics() {
    const sel = $('#ckMicSel'), keep = sel.value || store.get('mic', '');
    const mics = (await navigator.mediaDevices.enumerateDevices()).filter((x) => x.kind === 'audioinput');
    sel.replaceChildren(...mics.map((m, i) => { const o = document.createElement('option'); o.value = m.deviceId; o.textContent = m.label || `Microphone ${i + 1}`; return o; }));
    if (mics.some((m) => m.deviceId === keep)) sel.value = keep;
    sel.hidden = mics.length < 2;
  }
  $('#ckMicSel').addEventListener('change', async () => {
    store.set('mic', $('#ckMicSel').value); heardMic = false; $('#ckMic').textContent = 'say something…'; $('#ckMic').className = 'small muted';
    stopAudio(); try { await startAudio(); setMicOn(true); } catch (err) { $('#ckMic').textContent = 'Microphone blocked: ' + err.message; }
  });
  $('#ivBack').addEventListener('click', () => { pending = null; stopCam(); stopAudio(); $('#ivCheck').hidden = true; $('#ivSetup').hidden = false; });
  $('#ckBeep').addEventListener('click', () => {
    const c = new AudioContext(), o = c.createOscillator(), g = c.createGain();
    o.frequency.value = 660; g.gain.value = 0.15; o.connect(g).connect(c.destination); o.start(); o.stop(c.currentTime + 0.4);
    o.onended = () => c.close();
  });
  $('#ckCam').addEventListener('click', async () => {
    if (cam) { stopCam(); return; }
    try {
      cam = await navigator.mediaDevices.getUserMedia({ video: { width: 320, height: 240 } });
      $('#selfView').srcObject = cam; $('#selfView').hidden = false; $('#ckCam').textContent = 'Turn camera off';
    } catch (err) { $('#ckCam').textContent = 'Camera blocked'; }
  });
  function stopCam() { if (cam) cam.getTracks().forEach((t) => t.stop()); cam = null; $('#selfView').hidden = true; $('#selfView').srcObject = null; $('#ckCam').textContent = 'Turn camera on'; }
  $('#ivJoin').addEventListener('click', async () => {
    if (!pending) return;
    $('#ivJoin').disabled = true;
    let d;
    try { d = await pending; } catch (err) { $('#ivJoin').disabled = false; return; } finally { $('#ivJoin').disabled = false; }
    try { await startAudio(); } catch (err) { $('#ivPrep').textContent = 'Microphone blocked: ' + err.message; return; }
    pending = null;
    const useLk = d.kind === 'resume' && info.livekit && $('#ivEngine').value === 'livekit';
    store.set('engine', $('#ivEngine').value);
    iv = { id: d.id, kind: d.kind, lk: useLk, minutes: d.setup.minutes, n: d.questions.length, started: 0, notes: new Set(), timer: null };
    $('#ivCheck').hidden = true; $('#ivLive').hidden = false; $('#resumeBox').hidden = true;
    $('#ivQs').textContent = d.kind === 'resume' ? `Resume interview · ${d.questions.length} questions` : `${d.setup.track} · ${d.setup.level} · ${d.questions.length} question(s)`;
    $('#ivLiveTip').textContent = d.kind === 'resume' ? 'Answer out loud. Pause to think whenever you need.' : 'Answer out loud. Send code with the code box below; the interviewer reads it.';
    $('#ivClock').textContent = fmt(iv.minutes * 60);
    $('#ivResult').replaceChildren(); $('#cards').replaceChildren(); $('#log').replaceChildren();
    if (d.kind === 'dsa') {
      $('#code').closest('details').open = true; $('#code').value = '';
      $('#code').closest('details').querySelector('summary').textContent = 'Code box: write your C++ here and send it to the interviewer';
    }
    $('#ivRepeat').hidden = $('#ivMute').hidden = $('#lkBox').hidden = !useLk;
    $('#ivNext').hidden = useLk;
    $('#ivDone').textContent = useLk ? 'Finish answer' : 'Done answering';
    if (useLk) { stopAudio(); await joinLiveKit(iv); return; }
    wantLive = true; resumeHandle = null; setGo(true); $('#go').textContent = 'Interview running'; connect();
  });
  $('#ivDone').addEventListener('click', () => { if (iv && iv.lk) { lkCall('vc.finish-answer'); return; } if (ws && ws.readyState === 1) { ws.send(JSON.stringify({ type: 'nudge', what: 'done' })); line('sys', 'You finished your answer.'); } });
  $('#ivNext').addEventListener('click', () => { if (ws && ws.readyState === 1) { ws.send(JSON.stringify({ type: 'nudge', what: 'next' })); line('sys', 'Moving to the next question…'); } });
  // ---------- LiveKit interviewer (Honu design): room + worker + captions + Finish answer / Repeat question RPCs
  const lk = { room: null, agent: null, index: 0, total: 0, seq: -1, muted: false };
  async function joinLiveKit(cur) {
    const L = window.LivekitClient;
    $('#lkState').textContent = 'Starting the interviewer…'; $('#lkQuestion').textContent = ''; $('#lkDraft').textContent = '';
    const r = await fetch(`/api/interviews/${cur.id}/room`, { method: 'POST', headers: headers() });
    if (!r.ok) { $('#lkState').textContent = 'Could not start: ' + await errText(r); return; }
    const t = await r.json();
    const room = new L.Room({ adaptiveStream: true, dynacast: true, audioCaptureDefaults: { echoCancellation: true, noiseSuppression: true, autoGainControl: true } });
    lk.room = room; lk.agent = null; lk.seq = -1;
    room.on(L.RoomEvent.TrackSubscribed, (track) => {
      if (track.kind === 'audio') { const a = track.attach(); a.className = 'lkaudio'; document.body.appendChild(a); }
    });
    room.on(L.RoomEvent.ParticipantConnected, (p) => { if (!lk.agent) lk.agent = p.identity; });
    room.on(L.RoomEvent.DataReceived, (payload, participant, _kind, topic) => {
      if (topic !== 'vc.interview') return;
      if (participant && !lk.agent) lk.agent = participant.identity;
      try { onLkEvent(JSON.parse(new TextDecoder().decode(payload))); } catch (e) { /* ignore a bad packet */ }
    });
    room.on(L.RoomEvent.Reconnected, () => { $('#lkState').textContent = 'Reconnected'; lkSync(); });
    room.on(L.RoomEvent.Reconnecting, () => { $('#lkState').textContent = 'Connection lost, reconnecting…'; });
    room.on(L.RoomEvent.Disconnected, () => { if (iv && iv.lk) $('#lkState').textContent = 'Disconnected. End the interview to get feedback on the saved answers.'; });
    try {
      await room.connect(t.url, t.token);
      const dev = $('#ckMicSel').value;
      await room.localParticipant.setMicrophoneEnabled(true, dev ? { deviceId: dev } : undefined);
    } catch (err) { $('#lkState').textContent = 'Could not join the room: ' + err.message; return; }
    // wait for the worker to be ready, like Honu's setup screen
    const t0 = Date.now();
    while (iv && iv.id === cur.id) {
      const s = await fetch(`/api/interviews/${cur.id}`, { headers: headers() }).then((x) => x.json()).catch(() => ({}));
      if (s.worker_state === 'ready' || s.worker_state === 'started') break;
      if (s.worker_state === 'failed' || Date.now() - t0 > 45000) {
        $('#lkState').replaceChildren('The interviewer did not start. ');
        const b = el('button', 'link', 'Try again'); b.type = 'button';
        b.addEventListener('click', () => { room.disconnect(); joinLiveKit(cur); }); $('#lkState').appendChild(b); return;
      }
      await new Promise((res) => setTimeout(res, 1000));
    }
    if (!iv) return;
    $('#lkState').textContent = 'Interviewer joined'; status('Interview live', 'live');
    startClock();
    line('sys', 'Connected. Answer out loud; your words appear under the question. Pause to think as long as you need.');
  }
  function onLkEvent(m) {
    switch (m.kind) {
      case 'question':
        lk.index = m.index; lk.total = m.total; lk.seq = -1;
        $('#lkQuestion').textContent = m.text; $('#lkDraft').textContent = '';
        $('#lkQuote').hidden = !m.quote; $('#lkQuote').textContent = m.quote ? 'From your resume: \u201c' + m.quote + '\u201d' : '';
        $('#lkProgress').textContent = `Question ${m.index + 1} of ${m.total}${m.topic ? ' · ' + m.topic : ''}`;
        line('coach', m.text); break;
      case 'draft':
        if (m.index !== lk.index || m.seq <= lk.seq) return;  // a late packet never replaces newer words
        lk.seq = m.seq; $('#lkDraft').textContent = m.text; break;
      case 'answer': line('you', m.text); $('#lkDraft').textContent = ''; break;
      case 'agent': $('#lkState').textContent = ({ speaking: 'Interviewer speaking', thinking: 'Checking your answer…', listening: 'Listening', initializing: 'Starting…' })[m.state] || m.state; break;
      case 'user': if (m.state === 'speaking') $('#lkState').textContent = 'You are speaking'; break;
      case 'save_error': case 'error': line('err', m.text); break;
      case 'complete': line('sys', 'That was the last question. Writing your feedback…'); setTimeout(() => iv && finishInterview(), 2500); break;
    }
  }
  async function lkCall(method) {
    if (!lk.room || !lk.agent) { line('err', 'The interviewer has not joined yet.'); return; }
    try {
      const res = await lk.room.localParticipant.performRpc({ destinationIdentity: lk.agent, method, payload: String(lk.index), responseTimeout: 15000 });
      if (method === 'vc.finish-answer') line('sys', 'Answer saved.');
      return res;
    } catch (err) { line('err', err.message || String(err)); }
  }
  async function lkSync() {
    const res = await lkCall('vc.state');
    if (!res) return;
    const st = JSON.parse(res);
    if (st.question) onLkEvent({ kind: 'question', index: st.index, total: st.total, text: st.question, topic: st.topic, quote: st.quote });
    if (st.draft) $('#lkDraft').textContent = st.draft;
  }
  $('#ivRepeat').addEventListener('click', () => lkCall('vc.repeat-question'));
  $('#ivMute').addEventListener('click', async () => {
    if (!lk.room) return;
    lk.muted = !lk.muted;
    await lk.room.localParticipant.setMicrophoneEnabled(!lk.muted);
    $('#ivMute').textContent = lk.muted ? 'Unmute' : 'Mute';
  });

  function startClock() {
    iv.started = Date.now();
    const per = (iv.minutes * 60) / iv.n;
    iv.timer = setInterval(() => {
      if (!iv) return;
      const used = (Date.now() - iv.started) / 1000, left = iv.minutes * 60 - used;
      $('#ivClock').textContent = left > 0 ? fmt(left) + ' left' : 'Time up';
      $('#ivClock').classList.toggle('err', left < 120);
      const note = (key, text) => { if (!iv.notes.has(key)) { iv.notes.add(key); if (!iv.lk && ws && ws.readyState === 1) ws.send(JSON.stringify({ type: 'text', text })); } };
      for (let q = 1; q < iv.n; q++) if (used >= per * q) note('q' + q, `(Time note: about ${Math.round(per / 60)} minutes per question have gone. Wrap up the current question and move on${iv.kind === 'resume' ? ' (call next_question)' : ''}.)`);
      if (left <= 120) note('2min', '(Time note: 2 minutes left in the interview. Start wrapping up.)');
      if (left <= 0) note('end', '(Time note: time is up. Thank the candidate and call end_interview.)');
    }, 1000);
  }
  async function finishInterview() {
    if (!iv) return;
    const id = iv.id;
    clearInterval(iv.timer); iv = null;
    if (lk.room) { lk.room.disconnect(); lk.room = null; }
    document.querySelectorAll('audio.lkaudio').forEach((a) => a.remove());
    wantLive = false; setGo(false); if (ws) ws.close(); stopAudio(); stopCam();
    $('#ivLive').hidden = true; setKind(kind);
    $('#code').closest('details').querySelector('summary').textContent = 'Paste my C++ code for review (Neon checks it)';
    status('Writing your report…');
    await getReport(id, true);
    status('Not connected'); loadHistory();
  }
  $('#ivEnd').addEventListener('click', () => {
    if (iv && iv.lk && $('#lkDraft').textContent.trim()) { $('#ivEndAsk').hidden = false; return; }  // offer to save the draft first
    finishInterview();
  });
  $('#ivEndSave').addEventListener('click', async () => { $('#ivEndAsk').hidden = true; await lkCall('vc.finish-answer'); finishInterview(); });
  $('#ivEndDrop').addEventListener('click', () => { $('#ivEndAsk').hidden = true; finishInterview(); });
  $('#ivEndBack').addEventListener('click', () => { $('#ivEndAsk').hidden = true; });
  window.addEventListener('beforeprint', () => document.querySelectorAll('.transcriptbox').forEach((x) => { x.open = true; }));
  window.addEventListener('afterprint', () => document.body.classList.remove('printing-report'));

  async function getReport(id, end) {
    const box = $('#ivResult');
    box.replaceChildren(Object.assign(document.createElement('div'), { className: 'panel muted', textContent: 'Grading the whole interview… (up to a minute)' }));
    const r = await fetch(`/api/interviews/${id}${end ? '/end' : ''}`, { method: end ? 'POST' : 'GET', headers: headers() });
    if (!r.ok) {
      // grading failed: still show the saved answers, and offer a retry (as in Honu)
      box.firstChild.replaceChildren('Could not write the feedback: ' + (await errText(r)) + ' ');
      const b = el('button', 'link', 'Retry feedback'); b.type = 'button'; b.addEventListener('click', () => getReport(id, true)); box.firstChild.appendChild(b);
      const g = await fetch(`/api/interviews/${id}`, { headers: headers() });
      if (g.ok) { const t = await g.json(); const det = el('div', 'panel'); det.appendChild(el('h3', null, 'Your answers so far')); t.messages.forEach((m) => det.appendChild(el('div', 'msg ' + (m.who === 'candidate' ? 'you' : 'coach'), m.text))); box.appendChild(det); }
      return;
    }
    const d = await r.json();
    if (d.status !== 'done') {
      box.firstChild.replaceChildren('This interview has no report yet. ');
      const b = Object.assign(document.createElement('button'), { className: 'link', textContent: 'Grade it now', type: 'button' });
      b.addEventListener('click', () => getReport(id, true)); box.firstChild.appendChild(b); return;
    }
    renderReport(d);
  }
  function el(tag, cls, text) { const e = document.createElement(tag); if (cls) e.className = cls; if (text != null) e.textContent = text; return e; }
  function renderReport(d) {
    const res = d.result, box = el('article', 'panel report');
    const when = new Date(d.created * 1000).toLocaleString();
    box.appendChild(el('h2', null, d.kind === 'resume' ? `Resume interview feedback · ${d.setup.track}` : `Interview report · ${d.setup.track} · ${d.setup.level}`));
    box.appendChild(el('div', 'muted small', `${when} · ${d.messages.length} turns · ${d.hints} hint(s)`));
    const sc = el('div', 'score'); sc.append(el('span', 'big', `${res.overall_score}/${res.out_of || (d.kind === 'resume' && res.overall_score > 10 ? 100 : 10)}`), el('span', 'verdict', res.verdict)); box.appendChild(sc);
    const pr = el('button', 'noprint', 'Print or save PDF'); pr.type = 'button'; pr.addEventListener('click', () => { document.body.classList.add('printing-report'); window.print(); }); box.appendChild(pr);
    box.appendChild(el('p', null, res.summary));
    box.appendChild(el('h3', null, 'Scores'));
    (res.rubric || []).forEach((x) => {
      const b = el('div', 'bar'); const t = el('div', 'track'); const f = el('div', 'fill'); f.style.width = Math.max(0, Math.min(10, x.score)) * 10 + '%'; t.appendChild(f);
      b.append(el('span', null, x.area), t, el('b', null, `${x.score}`), el('span', 'why', x.comment)); box.appendChild(b);
    });
    box.appendChild(el('h3', null, 'Questions'));
    (res.questions || []).forEach((q) => {
      const card = (d.questions || []).find((c) => c.id === q.id) || {};
      const div = el('div', 'qres');
      div.appendChild(el('div', null, d.kind === 'resume' ? `${q.id}. ${card.title || ''}` : `${q.id} ${card.title || ''}: ${q.outcome}`));
      if (d.kind === 'resume') div.appendChild(el('b', 'small', q.outcome));
      div.appendChild(el('div', 'small', q.comment));
      if (q.better_approach) div.appendChild(el('div', 'small muted', (d.kind === 'resume' ? 'A stronger answer: ' : 'Better approach: ') + q.better_approach));
      if (card.key_idea || card.cpp) {
        const b = el('button', 'link', 'Open the full solution notes'); b.type = 'button';
        b.addEventListener('click', () => showCard(card)); div.appendChild(b);
      }
      box.appendChild(div);
    });
    const list = (title, items) => { if (!items || !items.length) return; box.appendChild(el('h3', null, title)); const ul = el('ul'); items.forEach((x) => ul.appendChild(el('li', null, x))); box.appendChild(ul); };
    list('What went well', res.strengths); list('What to improve', res.improvements); list('Next steps', res.next_steps);
    if ((res.practice_problems || []).length) {
      box.appendChild(el('h3', null, 'Practise next'));
      const ul = el('ul');
      res.practice_problems.forEach((p) => { const li = el('li'); const b = el('button', 'link', `${p.id} ${p.title}`); b.type = 'button'; b.addEventListener('click', () => openProblem(p.id)); li.append(b, ` (${p.why})`); ul.appendChild(li); });
      box.appendChild(ul);
    }
    const det = el('details'); det.appendChild(el('summary', null, 'Full transcript')); det.className = 'transcriptbox';
    d.messages.forEach((m) => det.appendChild(el('div', 'msg ' + (m.who === 'candidate' ? 'you' : 'coach'), `[${fmt(m.t || 0)}] ${m.text}`)));
    (d.code || []).forEach((c) => det.appendChild(codeBlock(c.text)));
    box.appendChild(det);
    $('#ivResult').replaceChildren(box);
    box.scrollIntoView({ behavior: 'smooth', block: 'start' });
  }
  async function loadHistory() {
    if (!$('#pass').value) return;
    const r = await fetch('/api/interviews', { headers: headers() });
    const ul = $('#ivHist'); ul.replaceChildren();
    if (!r.ok) return;
    const items = await r.json();
    items.forEach((h) => {
      const what = h.kind === 'resume' ? `Resume interview (${h.questions.length} Qs)` : `${h.track} ${h.level} · ${h.questions.join(', ')}`;
      const li = el('li', null, `${new Date(h.created * 1000).toLocaleDateString()} · ${what} · ${h.score != null ? h.score + '/10 ' + (h.verdict || '') : h.status.replace('_', ' ')}`);
      li.addEventListener('click', () => getReport(h.id, false));
      ul.appendChild(li);
    });
    if (!items.length) ul.appendChild(el('li', 'muted', 'No interviews yet.'));
  }
  $('#ivHistWrap').addEventListener('toggle', () => { if ($('#ivHistWrap').open) loadHistory(); });

  // ---------- search and cards
  function headers() { return { 'X-Passcode': $('#pass').value }; }
  $('#searchForm').addEventListener('submit', async (e) => {
    e.preventDefault();
    const q = $('#q').value.trim(); if (!q) return;
    const r = await fetch(`/api/search?q=${encodeURIComponent(q)}&source=${$('#src').value}&k=30`, { headers: headers() });
    const ul = $('#results'); ul.replaceChildren();
    if (!r.ok) { ul.innerHTML = '<li>Enter the passcode first.</li>'; return; }
    for (const d of await r.json()) {
      const li = document.createElement('li');
      li.innerHTML = `<b></b> <span></span> <span class="muted small"></span>`;
      li.children[0].textContent = d.id; li.children[1].textContent = d.title || '';
      li.children[2].textContent = ` ${info.labels[d.src] || d.src}${d.rating ? ' · ' + d.rating : ''} · ${(d.patterns || []).join(', ')}`;
      li.addEventListener('click', () => openProblem(d.id));
      ul.appendChild(li);
    }
    if (!ul.children.length) ul.innerHTML = '<li class="muted">No matches.</li>';
  });
  async function openProblem(id) {
    const r = await fetch(`/api/problem/${encodeURIComponent(id)}`, { headers: headers() });
    if (r.ok) showCard(await r.json());
  }

  const TABS = [['statement', 'Problem'], ['key_idea', 'Key idea'], ['steps', 'Steps'], ['dry_run', 'Dry run'],
    ['cpp', 'C++'], ['complexity', 'Complexity'], ['tests', 'Tests'], ['notes', 'Notes'], ['related', 'Related']];
  function showCard(c, focus) {
    const old = document.querySelector(`.card[data-id="${CSS.escape(c.id)}"]`);
    if (old) old.remove();
    const el = $('#cardTpl').content.firstElementChild.cloneNode(true);
    el.dataset.id = c.id;
    el.querySelector('.cid').textContent = c.id;
    el.querySelector('.ctitle').textContent = c.title || '';
    el.querySelector('.cmeta').textContent = [c.source, c.rating && 'rating ' + c.rating, c.difficulty, (c.patterns || []).join(', ')].filter(Boolean).join(' · ');
    const tabs = el.querySelector('.tabs'), body = el.querySelector('.tabbody');
    const stmt = [c.brief, c.statement, c.sample && 'Sample / constraints: ' + c.sample].filter(Boolean).join('\n\n');
    const content = { ...c, statement: stmt, tests: (c.tests || []).map((t, i) => `Test ${i + 1}\nInput:\n${t.input}\nExpected:\n${t.output}`).join('\n\n') };
    const avail = TABS.filter(([k]) => content[k]);
    function show(k) {
      tabs.querySelectorAll('button').forEach((b) => b.classList.toggle('on', b.dataset.k === k));
      body.replaceChildren();
      if (k === 'cpp') body.appendChild(codeBlock(content.cpp)); else body.textContent = content[k];
    }
    avail.forEach(([k, label]) => {
      const b = document.createElement('button'); b.textContent = label; b.dataset.k = k; b.type = 'button';
      b.addEventListener('click', () => show(k)); tabs.appendChild(b);
    });
    const f = { all: 'statement', dry_run: 'dry_run', steps: 'steps', cpp: 'cpp', statement: 'statement' }[focus || 'all'];
    show(avail.some(([k]) => k === f) ? f : (avail[0] || ['statement'])[0]);
    if (c.interview) el.querySelector('.coachme').remove();
    else el.querySelector('.coachme').addEventListener('click', () => {
      focusId = c.id;
      if (ws && ws.readyState === 1) ws.send(JSON.stringify({ type: 'focus', id: c.id }));
      else line('sys', `Press "Start talking" and the coach will start on ${c.id}.`);
    });
    $('#cards').prepend(el);
    while ($('#cards').children.length > 8) $('#cards').lastElementChild.remove();
  }
  function codeBlock(code) {
    const pre = document.createElement('pre');
    const btn = document.createElement('button'); btn.className = 'copy'; btn.textContent = 'Copy'; btn.type = 'button';
    btn.addEventListener('click', () => { navigator.clipboard.writeText(code).then(() => { btn.textContent = 'Copied'; }); });
    const codeEl = document.createElement('code'); codeEl.textContent = code;
    pre.append(btn, codeEl); return pre;
  }
  function showNeon(m) {
    const el = document.createElement('article'); el.className = 'panel card neon';
    const h = document.createElement('div'); h.innerHTML = '<b>Gemini Neon</b> <span class="muted small"></span>';
    h.querySelector('span').textContent = (m.question || '').slice(0, 140);
    const body = document.createElement('div'); body.className = 'tabbody';
    // text with ``` code blocks
    m.text.split(/```[a-zA-Z+]*\n?/).forEach((part, i) => {
      if (!part.trim()) return;
      if (i % 2) body.appendChild(codeBlock(part.replace(/\n$/, '')));
      else { const p = document.createElement('p'); p.textContent = part.trim(); body.appendChild(p); }
    });
    el.append(h, body); $('#cards').prepend(el);
  }
  setKind(kind);
})();
