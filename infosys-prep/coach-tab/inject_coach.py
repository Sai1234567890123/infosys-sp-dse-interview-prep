"""Add the in-page voice coach tab to the guide. Idempotent: removes any earlier copy first.

Usage: python3 coach-tab/inject_coach.py website/index.html
"""
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent

CSS = """<style id="co-css">
#tab-coach .co-bar{display:flex;flex-wrap:wrap;gap:8px;align-items:center;margin:8px 0}
#tab-coach .co-bar label{font-size:13px;color:var(--muted);display:flex;gap:6px;align-items:center}
#tab-coach select,#tab-coach textarea{font:inherit;background:var(--surface);color:var(--text);border:1px solid var(--border);border-radius:8px;padding:6px 8px}
#tab-coach textarea{width:100%;box-sizing:border-box}
#tab-coach button{font:inherit;cursor:pointer;border-radius:8px;border:1px solid var(--border);background:var(--surface);color:var(--text);padding:7px 12px}
#tab-coach button.co-main{background:var(--accent);border-color:var(--accent);color:#fff;font-weight:600}
#tab-coach button.co-live{background:#b3261e;border-color:#b3261e;color:#fff}
#tab-coach button:disabled{opacity:.55;cursor:default}
#co-status{font-size:13px;color:var(--muted);margin:4px 0 8px}
#co-partial{min-height:1.2em;font-style:italic;color:var(--muted);margin:4px 0}
#co-log{display:flex;flex-direction:column;gap:8px;margin:10px 0}
.co-msg{border:1px solid var(--border);border-radius:10px;padding:8px 12px;max-width:100%;box-sizing:border-box;overflow-wrap:anywhere}
.co-user{background:var(--accent-soft);align-self:flex-end;max-width:85%}
.co-assistant{background:var(--surface)}
.co-msg pre,#co-card pre{background:var(--code);color:#e6e9ef;padding:10px;border-radius:8px;overflow:auto;font-size:13px}
.co-pl{white-space:pre-wrap;margin:4px 0}
#co-card{border:1px solid var(--border);background:var(--surface);border-radius:10px;padding:10px 14px;margin:10px 0}
#tab-coach .co-tries{display:flex;flex-wrap:wrap;gap:6px;margin:6px 0}
#tab-coach .co-try{font-size:13px;padding:5px 10px;border-radius:999px}
</style>
"""

SECTION = """  <section id="tab-coach" class="hidden">
    <div class="section">
      <h2>Voice coach</h2>
      <p class="meta">Talk or type. The coach searches every problem on this page (Infosys sheet, 2026 papers, LeetCode, Codeforces, Kumar K and the Cloud DB), hints step by step, quizzes you like an interviewer and reviews your C++. Same modes and rules as the Gemini coach, running right here.</p>
      <div id="co-status" role="status" aria-live="polite">Loading…</div>
      <div class="co-bar">
        <label>Mode <select id="co-mode">
          <option value="coach">Coach (hints first)</option>
          <option value="explain">Explain fully</option>
          <option value="quiz">Quiz / mock interview</option>
          <option value="review">Review my code</option>
        </select></label>
        <label>Voice <select id="co-engine"><option value="claude">Claude voice</option><option value="browser">Browser voice (up to 5x)</option></select></label>
        <select id="co-voice" aria-label="Claude voice"><option value="buttery">Buttery</option><option value="airy">Airy</option><option value="glassy">Glassy</option><option value="rounded">Rounded</option></select>
        <label>Speed <select id="co-rate"></select></label>
        <label><input type="checkbox" id="co-speak" checked> Speak replies</label>
      </div>
      <div class="co-tries">
        <button class="co-try">Quiz me on a DP problem rated 1600</button>
        <button class="co-try">Explain the key idea of CF 1101C</button>
        <button class="co-try">Give me a likely Infosys 2026 greedy question and coach me through it</button>
        <button class="co-try">Which patterns come up most in Infosys SP papers?</button>
      </div>
      <div id="co-log" aria-live="polite"></div>
      <div id="co-partial"></div>
      <div id="co-codewrap" class="hidden"><textarea id="co-code" rows="8" placeholder="Paste your C++ here, then ask e.g. 'why does this fail on large n?'"></textarea></div>
      <textarea id="co-input" rows="2" placeholder="Ask anything, e.g. 'coach me on LC 322' (Enter to send, Shift+Enter for a new line)"></textarea>
      <div class="co-bar">
        <button id="co-mic" class="co-main hidden">🎤 Speak</button>
        <button id="co-send" class="co-main">Send</button>
        <button id="co-cancel" class="hidden">Stop thinking</button>
        <button id="co-stop">Stop voice</button>
        <button id="co-new">New session</button>
      </div>
      <div id="co-card" class="hidden"></div>
    </div>
  </section>
"""

BUTTON = '    <button role="tab" data-tab="coach" aria-selected="false">Claude voice coach</button>\n'

INFO = """    <div class="section" id="voice-coach-info">
      <h2>Voice coach (new)</h2>
      <ul>
        <li><b>Open the Voice coach tab</b> on this page. Press 🎤 Speak (Chrome, Edge or the Claude app) or type. It knows every problem in this guide, coaches with hints, runs mock interviews and reviews your C++. Allow the microphone and Claude when the page asks.</li>
        <li>Speed: Claude voice goes up to 1.5x; pick Browser voice for 2x to 5x.</li>
        <li>The separate Gemini coach in your Google Cloud still works: run <code>gcloud run services proxy voice-coach --region asia-south1 --port 8080</code> in Cloud Shell, then Web preview, port 8080.</li>
      </ul>
    </div>
"""


def main(path):
    p = Path(path)
    s = p.read_text()
    s = re.sub(r'<style id="co-css">.*?</style>\n', '', s, flags=re.S)
    s = re.sub(r'  <section id="tab-coach" class="hidden">.*?\n  </section>\n', '', s, flags=re.S)
    s = re.sub(r' *<button role="tab" data-tab="coach"[^\n]*\n', '', s)
    s = re.sub(r'<script id="coach-js">.*?</script>\n', '', s, flags=re.S)
    if 'vc-open-btn' not in s:  # keep the live (Gemini) coach panel when it is there
        s = re.sub(r'    <div class="section" id="voice-coach-info">.*?\n    </div>\n', INFO, s, count=1, flags=re.S)
    s = s.replace('</head>', CSS + '</head>', 1)
    start = '    <button role="tab" data-tab="start" aria-selected="true">Start here</button>\n'
    assert start in s
    s = s.replace(start, start + BUTTON, 1)
    anchor = '  <section id="tab-inf" class="hidden">'
    assert anchor in s
    s = s.replace(anchor, SECTION + anchor, 1)
    js = (HERE / 'coach_tab.js').read_text().replace('</script', '<\\/script')
    i = s.rfind('</body>')
    s = s[:i] + '<script id="coach-js">\n' + js + '</script>\n' + s[i:]
    p.write_text(s)
    print('ok', len(s))


if __name__ == '__main__':
    main(sys.argv[1])
