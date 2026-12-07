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
  let resumeHandle = null, wantLive = false, wsFatal = false, coachLine = null, youLine = null, focusId = null;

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
        const stream = await navigator.mediaDevices.getUserMedia({ audio: { echoCancellation: true, noiseSuppression: true, autoGainControl: true, channelCount: 1 } });
        const c = new AudioContext();
        try {
          await c.resume();
          await c.audioWorklet.addModule('/static/worklets.js');
          const node = new AudioWorkletNode(c, 'mic-capture');
          c.createMediaStreamSource(stream).connect(node);
          node.port.onmessage = (e) => {
            if (e.data instanceof ArrayBuffer) { if (ws && ws.readyState === 1) ws.send(e.data); }
            else if ('level' in e.data) $('#level').style.width = Math.min(100, e.data.level * 300) + '%';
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
    wsFatal = false;
    ws = new WebSocket(`${proto}://${location.host}/ws`);
    ws.binaryType = 'arraybuffer';
    status('Connecting…');
    ws.onopen = () => ws.send(JSON.stringify({
      passcode: $('#pass').value, mode: $('#mode').value, lang: $('#lang').value, speed: String(speed),
      model: $('#model').value, resume: resumeHandle, focus: focusId,
    }));
    ws.onmessage = (e) => {
      if (e.data instanceof ArrayBuffer) { if (player) player.port.postMessage(e.data, [e.data]); return; }
      const m = JSON.parse(e.data);
      switch (m.type) {
        case 'ready': wsFatal = false; status('Listening', 'live'); line('sys', `Connected to ${m.model}${m.neon ? ' with ' + m.neon + ' for deep answers' : ''}. Say hi, or ask about a problem.`); break;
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
        case 'error': if (m.fatal) wsFatal = true; line('err', m.text); status('Error', 'err'); break;
      }
    };
    ws.onclose = (e) => {
      ws = null;
      if (e.code === 4001) { wantLive = false; setGo(false); stopAudio(); status('Wrong passcode', 'err'); }
      else if (wantLive && (wsFatal || e.code === 4002)) { wantLive = false; setGo(false); stopAudio(); status('Error', 'err'); }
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
    })[m.name] || m.name;
  }
  function restart() { resumeHandle = null; if (ws) ws.close(); }
  function setGo(on) { const b = $('#go'); b.textContent = on ? 'Stop' : 'Start talking'; b.classList.toggle('stop', on); }

  $('#go').addEventListener('click', async () => {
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
    if (sendJSON({ type: 'code', text: c, note: $('#codeNote').value })) line('you', '(sent my code for review)');
  });

  $('#checkBtn').addEventListener('click', async () => {
    const out = $('#checkOut'); out.textContent = 'Checking (up to a minute)…';
    const r = await fetch('/api/check', { headers: headers() });
    if (!r.ok) { out.textContent = r.status === 401 ? 'Enter the passcode first.' : 'Check failed: ' + r.status; return; }
    const d = await r.json();
    out.textContent = '';
    line('sys', `Model check (${d.backend}):\n` + d.results.map((x) => `${x.ok ? 'OK ' : 'NO '} ${x.model}: ${x.detail}`).join('\n'));
  });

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
    el.querySelector('.coachme').addEventListener('click', () => {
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
})();
