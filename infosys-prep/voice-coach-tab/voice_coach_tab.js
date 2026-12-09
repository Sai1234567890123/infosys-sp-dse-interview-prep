(() => {
  const g = id => document.getElementById(id);
  const sectionEl = g('tab-vcoach');
  if (!sectionEl) return;

  // Toggle this tab alongside existing tabs (start, y2026, lc, pb, cdb, inf, ...)
  document.querySelectorAll('nav.tabs button').forEach(b => b.addEventListener('click', () => {
    const active = b.dataset.tab === 'vcoach';
    sectionEl.classList.toggle('hidden', !active);
    if (active) refreshInfo();
  }));

  const store = {
    get: (k, d) => { try { const v = localStorage.getItem('vc_' + k); return v === null ? d : v; } catch { return d; } },
    set: (k, v) => { try { localStorage.setItem('vc_' + k, v); } catch {} },
  };

  function defaultHost() {
    const proto = location.protocol;
    const h = location.hostname || '';
    const p = location.port || '';
    if (proto.startsWith('http') && (p === '8080' || h.endsWith('.run.app') || h.includes('cloudshell') || h.endsWith('.googleusercontent.com'))) {
      return location.origin;
    }
    if (h.endsWith('.github.io') || proto === 'https:') return 'https://voice-coach-3rpiqnhwdq-el.a.run.app';
    return 'http://127.0.0.1:8080';
  }

  let speed = parseFloat(store.get('speed', '1')) || 1;
  let hostVal = store.get('host', '') || defaultHost();
  let ws = null;
  let wantLive = false;
  let wsFatal = false;
  let resumeHandle = null;
  let pendingFocus = null;
  let micCtx = null, playCtx = null, stream = null, micNode = null, player = null;
  let audioBusy = false;
  let reconnTimer = null;
  let coachLine = null, youLine = null;
  let infoLoadedFor = '';

  const hostInput = g('vc-host');
  const passInput = g('vc-pass');
  const modeSel = g('vc-mode');
  const langSel = g('vc-lang');
  if (langSel) {
    langSel.value = store.get('lang', 'en') || 'en';
    langSel.addEventListener('change', () => {
      store.set('lang', langSel.value);
      if (wantLive) appendLine('sys', 'Language changed. Press Stop, then Start talking again to use it.');
    });
  }
  const statusEl = g('vc-status');
  const kbBadge = g('vc-kb-badge');
  const talkBtn = g('vc-talk');
  const checkBtn = g('vc-check');
  const pttBox = g('vc-ptt');
  const meterBar = g('vc-meter');
  const logEl = g('vc-log');
  const cardsEl = g('vc-cards');

  hostInput.value = hostVal;
  passInput.value = store.get('pass', '');
  passInput.addEventListener('input', () => store.set('pass', passInput.value));
  hostInput.addEventListener('change', () => {
    hostVal = (hostInput.value || '').trim().replace(/\/+$/, '') || defaultHost();
    hostInput.value = hostVal;
    store.set('host', hostVal);
    infoLoadedFor = '';
    refreshInfo();
  });
  g('vc-host-reset').addEventListener('click', () => {
    hostVal = defaultHost();
    hostInput.value = hostVal;
    store.set('host', hostVal);
    infoLoadedFor = '';
    refreshInfo();
  });

  const apiUrl = (path) => (hostInput.value.trim().replace(/\/+$/, '') || defaultHost()) + path;
  const wsUrl = () => apiUrl('/ws').replace(/^http:/i, 'ws:').replace(/^https:/i, 'wss:');

  function setStatus(txt, cls) {
    statusEl.textContent = txt;
    statusEl.className = 'vc-pill' + (cls ? ' ' + cls : '');
  }

  function appendLine(who, txt) {
    if (who === 'coach' && coachLine) { coachLine.lastChild.textContent += txt; logEl.scrollTop = logEl.scrollHeight; return; }
    if (who === 'you' && youLine) { youLine.lastChild.textContent += txt; logEl.scrollTop = logEl.scrollHeight; return; }
    const d = document.createElement('div');
    d.className = 'vc-line ' + who;
    const tag = document.createElement('span');
    tag.className = 'vc-who';
    tag.textContent = who === 'you' ? 'You: ' : who === 'coach' ? 'Coach: ' : who === 'err' ? 'Error: ' : '• ';
    d.append(tag, document.createTextNode(txt));
    logEl.append(d);
    logEl.scrollTop = logEl.scrollHeight;
    if (who === 'coach') { coachLine = d; youLine = null; }
    else if (who === 'you') { youLine = d; coachLine = null; }
    else { coachLine = null; youLine = null; }
  }

  function diagnoseConnError(err, context) {
    const inIframe = (() => { try { return window.self !== window.top; } catch { return true; } })();
    const msg = (err && err.message) ? err.message : String(err || 'network error');
    if (inIframe && /^https:/i.test(location.protocol) && /^http:\/\/(127\.0\.0\.1|localhost)/i.test(apiUrl(''))) {
      return `${context} blocked by sandboxed iframe / browser CSP (${msg}). Open http://127.0.0.1:8080/guide/ directly in Chrome while cloud-run-proxy runs.`;
    }
    return `${context}: ${msg}. Check Voice Coach server URL (${apiUrl('')}) and ensure cloud-run-proxy is running on 127.0.0.1:8080.`;
  }

  document.querySelectorAll('.vc-spd').forEach(b => {
    b.classList.toggle('on', parseFloat(b.dataset.speed) === speed);
    b.addEventListener('click', () => {
      speed = parseFloat(b.dataset.speed) || 1;
      store.set('speed', String(speed));
      document.querySelectorAll('.vc-spd').forEach(x => x.classList.toggle('on', x === b));
      if (player) player.port.postMessage({ speed });
    });
  });

  async function refreshInfo() {
    const base = apiUrl('');
    if (infoLoadedFor === base) return;
    try {
      const r = await fetch(apiUrl('/api/info'));
      if (!r.ok) throw new Error('HTTP ' + r.status);
      const info = await r.json();
      infoLoadedFor = base;
      const models = (info.models || [info.model]).filter(Boolean).join(', ');
      kbBadge.textContent = `Connected: ${info.total} KB problems (built ${info.built || 'n/a'}) · Live: ${models} · Reviewer: ${info.neon || 'gemini'}`;
      kbBadge.className = 'vc-note ok';
      if (!wantLive) setStatus('Ready (' + base + ')', 'ok');
    } catch (err) {
      kbBadge.textContent = diagnoseConnError(err, 'Backend unreachable');
      kbBadge.className = 'vc-note warn';
      if (!wantLive) setStatus('Offline', 'warn');
    }
  }

  async function addInlineWorklets(ctx) {
    const src = (typeof VC_WORKLETS !== 'undefined') ? VC_WORKLETS : '';
    if (!src) throw new Error('AudioWorklet bundle missing');
    const blob = new Blob([src], { type: 'application/javascript' });
    const url = URL.createObjectURL(blob);
    try {
      await ctx.audioWorklet.addModule(url);
    } finally {
      URL.revokeObjectURL(url);
    }
  }

  async function startAudio() {
    while (audioBusy) await new Promise(r => setTimeout(r, 40));
    audioBusy = true;
    try {
      await stopAudioInner();
      const P = window.AudioContext || window.webkitAudioContext;
      playCtx = new P({ sampleRate: 24000 });
      await playCtx.resume();
      await addInlineWorklets(playCtx);
      player = new AudioWorkletNode(playCtx, 'player');
      player.port.postMessage({ speed });
      player.port.onmessage = e => {
        if (e.data && 'playing' in e.data) {
          setStatus(e.data.playing ? 'Coach speaking' : 'Listening', 'live');
        }
      };
      player.connect(playCtx.destination);

      stream = await navigator.mediaDevices.getUserMedia({
        audio: { echoCancellation: true, noiseSuppression: true, autoGainControl: true, channelCount: 1 },
      });
      micCtx = new P({ sampleRate: 16000 });
      await micCtx.resume();
      await addInlineWorklets(micCtx);
      micNode = new AudioWorkletNode(micCtx, 'mic-capture');
      micNode.port.onmessage = e => {
        if (e.data instanceof ArrayBuffer) {
          if (ws && ws.readyState === 1) ws.send(e.data);
        } else if (e.data && 'level' in e.data) {
          meterBar.style.width = Math.min(100, Math.round(e.data.level * 500)) + '%';
        }
      };
      micCtx.createMediaStreamSource(stream).connect(micNode);
      setMicOn(!pttBox.checked);
    } catch (err) {
      await stopAudioInner();
      throw err;
    } finally {
      audioBusy = false;
    }
  }

  function setMicOn(on) {
    if (micNode) micNode.port.postMessage({ on });
  }

  async function stopAudioInner() {
    try { if (stream) stream.getTracks().forEach(t => t.stop()); } catch {}
    try { if (micCtx && micCtx.state !== 'closed') await micCtx.close(); } catch {}
    try { if (playCtx && playCtx.state !== 'closed') await playCtx.close(); } catch {}
    stream = null; micCtx = null; playCtx = null; micNode = null; player = null;
    meterBar.style.width = '0%';
  }

  async function stopAll(reason) {
    wantLive = false;
    clearTimeout(reconnTimer);
    if (ws) { try { ws.close(1000); } catch {} ws = null; }
    await stopAudioInner();
    talkBtn.textContent = 'Start talking';
    talkBtn.classList.remove('on');
    setStatus(reason || 'Disconnected', reason && /error|wrong|fail/i.test(reason) ? 'warn' : '');
  }

  pttBox.addEventListener('change', () => setMicOn(!pttBox.checked));
  const isTypingTarget = e => e.target && /^(INPUT|TEXTAREA|SELECT)$/.test(e.target.tagName);
  window.addEventListener('keydown', e => {
    if (!wantLive || !pttBox.checked || isTypingTarget(e)) return;
    if (e.code === 'Space') { e.preventDefault(); if (!e.repeat) setMicOn(true); }
  });
  window.addEventListener('keyup', e => {
    if (!wantLive || !pttBox.checked || isTypingTarget(e)) return;
    if (e.code === 'Space') {
      setMicOn(false);
      if (ws && ws.readyState === 1) ws.send(JSON.stringify({ type: 'audio_end' }));
    }
  });

  function connectWs() {
    wsFatal = false;
    setStatus('Connecting…', '');
    try {
      ws = new WebSocket(wsUrl());
    } catch (err) {
      appendLine('err', diagnoseConnError(err, 'WebSocket failed'));
      stopAll('Connection error');
      return;
    }
    ws.binaryType = 'arraybuffer';
    ws.onopen = () => {
      ws.send(JSON.stringify({
        passcode: passInput.value,
        mode: modeSel.value,
        lang: langSel ? langSel.value : 'en',
        speed: String(speed),
        resume: resumeHandle,
        focus: pendingFocus,
      }));
      pendingFocus = null;
    };
    ws.onmessage = e => {
      if (e.data instanceof ArrayBuffer) {
        if (player) player.port.postMessage(e.data, [e.data]);
        return;
      }
      let m;
      try { m = JSON.parse(e.data); } catch { return; }
      switch (m.type) {
        case 'ready':
          setStatus('Listening (' + (m.model || 'live') + ')', 'live');
          appendLine('sys', `Connected (${m.model || 'live'} + ${m.neon || 'reviewer'}). Speak or type below.`);
          break;
        case 'transcript':
          appendLine(m.who === 'you' ? 'you' : 'coach', m.text || '');
          break;
        case 'tool':
          appendLine('sys', `Tool: ${m.name} ${m.args ? JSON.stringify(m.args) : ''}`);
          break;
        case 'cards':
          (m.items || []).forEach(showCard);
          break;
        case 'neon':
          showNeon(m);
          break;
        case 'turn_complete':
          coachLine = null; youLine = null;
          if (player) player.port.postMessage({ flush: true });
          break;
        case 'interrupted':
          coachLine = null;
          if (player) player.port.postMessage({ clear: true });
          break;
        case 'resume_handle':
          resumeHandle = m.handle;
          break;
        case 'go_away':
          appendLine('sys', 'Refreshing live session…');
          if (ws) ws.close(1000);
          break;
        case 'error':
          appendLine('err', m.text || 'Unknown server error');
          if (m.fatal) wsFatal = true;
          break;
      }
    };
    ws.onclose = ev => {
      ws = null;
      if (ev.code === 4001 || ev.code === 4002 || wsFatal) {
        stopAll(ev.code === 4001 ? 'Wrong passcode' : 'Session error');
        return;
      }
      if (wantLive) {
        setStatus('Reconnecting…', 'warn');
        clearTimeout(reconnTimer);
        reconnTimer = setTimeout(() => { if (wantLive) connectWs(); }, 1000);
      } else {
        setStatus('Disconnected', '');
      }
    };
    ws.onerror = () => {
      if (wantLive) appendLine('err', diagnoseConnError('WebSocket connection dropped', 'WebSocket'));
    };
  }

  talkBtn.addEventListener('click', async () => {
    if (wantLive) { await stopAll('Disconnected'); return; }
    if (!passInput.value) { appendLine('err', 'Type your passcode first.'); passInput.focus(); return; }
    resumeHandle = null;
    try {
      await startAudio();
    } catch (err) {
      appendLine('err', 'Microphone error: ' + err.message);
      return;
    }
    wantLive = true;
    talkBtn.textContent = 'Stop talking';
    talkBtn.classList.add('on');
    connectWs();
  });

  checkBtn.addEventListener('click', async () => {
    checkBtn.disabled = true;
    try {
      const r = await fetch(apiUrl('/api/check'), { headers: { 'X-Passcode': passInput.value } });
      if (r.status === 401) { appendLine('err', 'Wrong passcode.'); setStatus('Wrong passcode', 'warn'); return; }
      const d = await r.json();
      appendLine('sys', 'Backend: ' + (d.backend || 'unknown'));
      (d.results || []).forEach(x => appendLine(x.ok ? 'sys' : 'err', `${x.model}: ${x.ok ? 'OK' : 'FAIL'} — ${x.detail}`));
    } catch (err) {
      appendLine('err', diagnoseConnError(err, 'Model check failed'));
    } finally {
      checkBtn.disabled = false;
    }
  });

  g('vc-ask-form').addEventListener('submit', e => {
    e.preventDefault();
    const txt = g('vc-ask').value.trim();
    if (!txt) return;
    if (!ws || ws.readyState !== 1) { appendLine('err', 'Press Start talking first to open a live session.'); return; }
    ws.send(JSON.stringify({ type: 'text', text: txt }));
    appendLine('you', txt);
    g('vc-ask').value = '';
  });

  g('vc-send-code').addEventListener('click', () => {
    const code = g('vc-code').value.trim();
    if (!code) { appendLine('err', 'Paste C++ code first.'); return; }
    if (!ws || ws.readyState !== 1) { appendLine('err', 'Press Start talking first, then click Review my C++.'); return; }
    ws.send(JSON.stringify({ type: 'code', text: code, note: g('vc-note').value.trim() }));
    appendLine('you', '[Sent C++ code for Gemini deep review]');
  });

  g('vc-search-form').addEventListener('submit', async e => {
    e.preventDefault();
    const qtxt = g('vc-search-q').value.trim();
    if (!qtxt) return;
    const src = g('vc-search-src').value;
    const list = g('vc-search-results');
    list.textContent = 'Searching…';
    try {
      const url = apiUrl('/api/search?q=' + encodeURIComponent(qtxt) + (src ? '&source=' + encodeURIComponent(src) : '') + '&k=12');
      const r = await fetch(url, { headers: { 'X-Passcode': passInput.value } });
      if (r.status === 401) { list.textContent = 'Wrong passcode.'; return; }
      const items = await r.json();
      list.replaceChildren();
      if (!items.length) { list.textContent = 'No matches found.'; return; }
      items.forEach(it => {
        const b = document.createElement('button');
        b.type = 'button';
        b.className = 'vc-hit';
        b.textContent = `${it.id} — ${it.title || ''}${it.rating ? ' (' + it.rating + ')' : ''}`;
        b.addEventListener('click', () => loadProblem(it.id));
        list.append(b);
      });
    } catch (err) {
      list.textContent = diagnoseConnError(err, 'Search failed');
    }
  });

  async function loadProblem(pid) {
    try {
      const r = await fetch(apiUrl('/api/problem/' + encodeURIComponent(pid)), { headers: { 'X-Passcode': passInput.value } });
      if (r.status === 401) { appendLine('err', 'Enter passcode first to load problem details.'); return; }
      if (!r.ok) { appendLine('err', 'Problem ' + pid + ' not found in KB.'); return; }
      const card = await r.json();
      showCard(card);
      if (ws && ws.readyState === 1) ws.send(JSON.stringify({ type: 'focus', id: card.id }));
      else pendingFocus = card.id;
    } catch (err) {
      appendLine('err', diagnoseConnError(err, 'Problem load failed'));
    }
  }

  function codeBlock(code) {
    const wrap = document.createElement('div');
    wrap.className = 'vc-codewrap';
    const btn = document.createElement('button');
    btn.type = 'button';
    btn.className = 'vc-copy';
    btn.textContent = 'Copy C++';
    btn.addEventListener('click', () => navigator.clipboard.writeText(code).then(() => { btn.textContent = 'Copied'; }));
    const pre = document.createElement('pre');
    pre.textContent = code;
    wrap.append(btn, pre);
    return wrap;
  }

  function showCard(c) {
    const art = document.createElement('article');
    art.className = 'section vc-card';
    const top = document.createElement('div');
    top.className = 'vc-card-head';
    const title = document.createElement('b');
    title.textContent = (c.id || '') + (c.title ? ' — ' + c.title : '');
    const meta = document.createElement('span');
    meta.className = 'vc-badge';
    meta.textContent = [c.source || c.src, c.rating ? 'rating ' + c.rating : c.difficulty, (c.patterns || []).join(', ')].filter(Boolean).join(' · ');
    top.append(title, meta);
    if (c.url) {
      const a = document.createElement('a');
      a.href = c.url; a.target = '_blank'; a.rel = 'noopener noreferrer'; a.textContent = 'Open link';
      top.append(a);
    }
    art.append(top);
    [['Statement', c.statement], ['Brief', c.brief], ['Key idea', c.key_idea], ['Steps', c.steps], ['Complexity', c.complexity], ['Notes', c.notes]]
      .forEach(([lbl, val]) => {
        if (!val) return;
        const det = document.createElement('details');
        det.open = (c.focus === 'all' || c.focus === lbl.toLowerCase() || lbl === 'Key idea');
        const sum = document.createElement('summary'); sum.textContent = lbl;
        const p = document.createElement('p'); p.className = 'y-pl'; p.textContent = String(val);
        det.append(sum, p); art.append(det);
      });
    if (c.cpp) {
      const det = document.createElement('details');
      det.open = c.focus === 'cpp';
      const sum = document.createElement('summary'); sum.textContent = 'C++ Solution';
      det.append(sum, codeBlock(c.cpp));
      art.append(det);
    }
    cardsEl.prepend(art);
  }

  function showNeon(m) {
    const art = document.createElement('article');
    art.className = 'section vc-card vc-neon';
    const h = document.createElement('div');
    h.className = 'vc-card-head';
    const b = document.createElement('b'); b.textContent = 'Gemini Deep Review';
    const sp = document.createElement('span'); sp.className = 'vc-badge'; sp.textContent = (m.question || '').slice(0, 120);
    h.append(b, sp);
    art.append(h);
    String(m.text || '').split(/```[a-zA-Z+]*\n?/).forEach((part, i) => {
      if (!part.trim()) return;
      if (i % 2) art.append(codeBlock(part.replace(/\n$/, '')));
      else { const p = document.createElement('p'); p.className = 'y-pl'; p.textContent = part.trim(); art.append(p); }
    });
    cardsEl.prepend(art);
  }

  window.openVoiceCoach = function (problemId) {
    const btn = document.querySelector('nav.tabs button[data-tab="vcoach"]');
    if (btn) btn.click();
    if (problemId) loadProblem(problemId);
  };

  const openBtn = g('vc-open-btn');
  if (openBtn) openBtn.addEventListener('click', () => window.openVoiceCoach());
})();
