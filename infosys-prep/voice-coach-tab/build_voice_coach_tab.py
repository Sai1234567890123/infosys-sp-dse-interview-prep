"""Inject the unified Live Voice Coach tab into website/index.html (idempotent)."""
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent
WEBSITE = ROOT.parent / "website" / "index.html"
WORKLETS = ROOT.parent.parent / "voice-coach" / "web" / "worklets.js"
TAB_JS = ROOT / "voice_coach_tab.js"

CSS = """<style id="vcoach-css">
#tab-vcoach .vc-grid{display:grid;grid-template-columns:1.05fr 1fr;gap:14px;align-items:start}
@media (max-width:900px){#tab-vcoach .vc-grid{grid-template-columns:1fr}}
#tab-vcoach .vc-row{display:flex;flex-wrap:wrap;gap:8px;align-items:center;margin-bottom:8px}
#tab-vcoach .vc-row input[type=text],#tab-vcoach .vc-row input[type=password],#tab-vcoach .vc-row input[type=search],#tab-vcoach .vc-row select{padding:6px 10px;border-radius:6px;border:1px solid rgba(128,128,128,.35);background:inherit;color:inherit}
#tab-vcoach textarea{width:100%;min-height:140px;font-family:ui-monospace,Consolas,monospace;font-size:12.5px;padding:8px;border-radius:6px;border:1px solid rgba(128,128,128,.35);background:inherit;color:inherit;box-sizing:border-box}
#tab-vcoach .vc-btn,#tab-start .vc-btn{padding:6px 12px;border-radius:6px;border:1px solid rgba(128,128,128,.4);background:rgba(128,128,128,.12);color:inherit;cursor:pointer;font-weight:600}
#tab-vcoach .vc-btn.primary,#tab-start .vc-btn.primary{background:#2563eb;border-color:#2563eb;color:#fff}
#tab-vcoach .vc-btn.on,#tab-vcoach .vc-spd.on{background:#16a34a;border-color:#16a34a;color:#fff}
#tab-vcoach .vc-spd{padding:4px 8px;border-radius:5px;border:1px solid rgba(128,128,128,.35);background:transparent;color:inherit;cursor:pointer;font-size:12px}
#tab-vcoach .vc-pill{display:inline-block;padding:3px 9px;border-radius:999px;font-size:12px;border:1px solid rgba(128,128,128,.35)}
#tab-vcoach .vc-pill.live{background:rgba(22,163,74,.18);border-color:#16a34a;color:#15803d}
#tab-vcoach .vc-pill.ok{background:rgba(37,99,235,.15);border-color:#2563eb}
#tab-vcoach .vc-pill.warn{background:rgba(220,38,38,.15);border-color:#dc2626;color:#dc2626}
#tab-vcoach .vc-meter-wrap{height:6px;background:rgba(128,128,128,.2);border-radius:999px;overflow:hidden;margin:6px 0 10px}
#tab-vcoach #vc-meter{height:100%;width:0;background:#16a34a;transition:width .08s linear}
#tab-vcoach #vc-log{max-height:280px;overflow:auto;padding:8px;border:1px solid rgba(128,128,128,.25);border-radius:6px;font-size:13.5px;line-height:1.45}
#tab-vcoach .vc-line{margin:4px 0}
#tab-vcoach .vc-line.you .vc-who{font-weight:700;color:#2563eb}
#tab-vcoach .vc-line.coach .vc-who{font-weight:700;color:#16a34a}
#tab-vcoach .vc-line.err{color:#dc2626}
#tab-vcoach .vc-line.sys{opacity:.8;font-size:12.5px}
#tab-vcoach .vc-note{font-size:12.5px;margin-bottom:8px;padding:6px 10px;border-radius:6px;border:1px solid rgba(128,128,128,.25)}
#tab-vcoach .vc-note.ok{border-color:rgba(22,163,74,.5)}
#tab-vcoach .vc-note.warn{border-color:rgba(220,38,38,.5)}
#tab-vcoach .vc-hits{display:flex;flex-wrap:wrap;gap:6px;margin-top:8px}
#tab-vcoach .vc-hit{padding:4px 8px;border-radius:5px;border:1px solid rgba(128,128,128,.35);background:transparent;color:inherit;cursor:pointer;font-size:12px;text-align:left}
#tab-vcoach .vc-card-head{display:flex;flex-wrap:wrap;gap:8px;align-items:center;justify-content:space-between;margin-bottom:6px}
#tab-vcoach .vc-badge{font-size:12px;opacity:.8}
#tab-vcoach .vc-codewrap{position:relative;margin-top:6px}
#tab-vcoach .vc-copy{position:absolute;top:6px;right:6px;padding:2px 8px;font-size:11.5px;cursor:pointer}
</style>"""

TAB_BTN = '    <button role="tab" data-tab="vcoach" aria-selected="false">Voice coach (live)</button>'

START_BOX = """    <div class="section" id="voice-coach-info">
      <h2>Voice coach (live on this page)</h2>
      <ul>
        <li>A live AI voice tutor that talks back, quizzes you on patterns, searches all <b>8,851</b> problems (Infosys, Codeforces, LeetCode, Playbook), and reviews your C++ with Gemini.</li>
        <li><b>Run all-in-one (recommended):</b> run <code>gcloud run services proxy voice-coach --region asia-south1 --port 8080</code> and open <code>http://127.0.0.1:8080/guide/</code> (or Web preview on port 8080 <code>/guide/</code>) — your private GCP proxy serves both this entire Prep Guide and the Live Voice Coach together with zero org-policy or iframe blocks.</li>
        <li>Type your passcode, press <b>Check models</b>, then <b>Start talking</b> and allow the microphone.</li>
        <li><button type="button" id="vc-open-btn" class="vc-btn primary">Open Voice Coach tab</button></li>
      </ul>
    </div>"""

SECTION = """  <section id="tab-vcoach" class="hidden">
    <div class="section">
      <div class="vc-card-head">
        <h2 style="margin:0">Live Voice Coach (Gemini Live + Deep Reviewer)</h2>
        <span id="vc-status" class="vc-pill">Not checked yet</span>
      </div>
      <div id="vc-kb-badge" class="vc-note">Checking backend connection…</div>
      <div class="vc-row">
        <label>Coach URL <input id="vc-host" type="text" style="min-width:240px" placeholder="http://127.0.0.1:8080"></label>
        <button id="vc-host-reset" type="button" class="vc-btn">Auto</button>
        <label>Passcode <input id="vc-pass" type="password" autocomplete="current-password" placeholder="Passcode"></label>
        <label>Mode
          <select id="vc-mode">
            <option value="coach">Coach (interview style)</option>
            <option value="explain">Explain deeply</option>
            <option value="quiz">Rapid quiz</option>
          </select>
        </label>
        <label>Language
          <select id="vc-lang">
            <option value="en">English</option>
            <option value="te">Telugu (తెలుగు)</option>
            <option value="te-en">Telugu + English mix</option>
          </select>
        </label>
        <span>Speed:
          <button type="button" class="vc-spd" data-speed="1">1x</button>
          <button type="button" class="vc-spd" data-speed="1.5">1.5x</button>
          <button type="button" class="vc-spd" data-speed="2">2x</button>
          <button type="button" class="vc-spd" data-speed="3">3x</button>
        </span>
      </div>
      <div class="vc-row">
        <button id="vc-check" type="button" class="vc-btn">Check models</button>
        <button id="vc-talk" type="button" class="vc-btn primary">Start talking</button>
        <label><input id="vc-ptt" type="checkbox"> Hold Space to talk</label>
      </div>
      <div class="vc-meter-wrap"><div id="vc-meter"></div></div>
    </div>

    <div class="vc-grid">
      <div>
        <div class="section">
          <h3 style="margin-top:0">Live Transcript &amp; Text Prompt</h3>
          <div id="vc-log"></div>
          <form id="vc-ask-form" class="vc-row" style="margin-top:8px;margin-bottom:0">
            <input id="vc-ask" type="search" style="flex:1;min-width:180px" placeholder="Type a question or ask to quiz you on CF 1101C…">
            <button type="submit" class="vc-btn primary">Send</button>
          </form>
        </div>

        <div class="section">
          <h3 style="margin-top:0">C++ Code Review</h3>
          <textarea id="vc-code" placeholder="Paste your C++ solution here for bug-hunting &amp; complexity review…"></textarea>
          <div class="vc-row" style="margin-top:8px;margin-bottom:0">
            <input id="vc-note" type="text" style="flex:1;min-width:160px" placeholder="Optional question / WA test note">
            <button id="vc-send-code" type="button" class="vc-btn primary">Review my C++</button>
          </div>
        </div>
      </div>

      <div>
        <div class="section">
          <h3 style="margin-top:0">Search 8,851 Problems (KB)</h3>
          <form id="vc-search-form" class="vc-row" style="margin-bottom:0">
            <input id="vc-search-q" type="search" style="flex:1;min-width:160px" placeholder="ID (CF 1101C, LC 300) or topic (bitmask dp)…">
            <select id="vc-search-src">
              <option value="">All</option>
              <option value="inf">Infosys</option>
              <option value="cf">Codeforces</option>
              <option value="lc">LeetCode</option>
              <option value="kg">Greedy</option>
              <option value="kd">DP</option>
            </select>
            <button type="submit" class="vc-btn">Search</button>
          </form>
          <div id="vc-search-results" class="vc-hits"></div>
        </div>
        <div id="vc-cards"></div>
      </div>
    </div>
  </section>"""


def main():
    html = WEBSITE.read_text(encoding="utf-8")
    worklets_src = WORKLETS.read_text(encoding="utf-8").replace("</script", "<\\/script")
    tab_js_src = TAB_JS.read_text(encoding="utf-8").replace("</script", "<\\/script")

    # Strip any prior vcoach injections for full idempotency
    html = re.sub(r'<style id="vcoach-css">.*?</style>\s*', "", html, flags=re.DOTALL)
    html = re.sub(r'    <button role="tab" data-tab="vcoach"[^>]*>.*?</button>\r?\n?', "", html)
    html = re.sub(r'  <section id="tab-vcoach" class="hidden">.*?</section>\r?\n?', "", html, flags=re.DOTALL)
    html = re.sub(r'<script id="vcoach-js">.*?</script>\r?\n?', "", html, flags=re.DOTALL)

    # Update #voice-coach-info block in Start here
    html, n_info = re.subn(
        r'    <div class="section" id="voice-coach-info">.*?    </div>',
        lambda _: START_BOX,
        html,
        count=1,
        flags=re.DOTALL,
    )
    assert n_info == 1, f"Expected 1 #voice-coach-info block, got {n_info}"

    # Inject CSS before </head>
    assert "</head>" in html
    html = html.replace("</head>", CSS + "\n</head>", 1)

    # Inject tab button right after Cloud DB button
    cdb_btn = '    <button role="tab" data-tab="cdb" aria-selected="false">Cloud DB (new)</button>'
    assert cdb_btn in html
    html = html.replace(cdb_btn, cdb_btn + "\n" + TAB_BTN, 1)

    # Inject <section id="tab-vcoach"> before <section id="tab-inf">
    inf_sec = '  <section id="tab-inf" class="hidden">'
    assert inf_sec in html
    html = html.replace(inf_sec, SECTION + "\n" + inf_sec, 1)

    # Inject <script id="vcoach-js"> before </body>
    script = f'<script id="vcoach-js">\nconst VC_WORKLETS = {json.dumps(worklets_src, ensure_ascii=True)};\n{tab_js_src}\n</script>\n'
    assert "</body>" in html
    html = html.replace("</body>", script + "</body>", 1)

    WEBSITE.write_text(html, encoding="utf-8")
    print(f"Updated {WEBSITE} ({len(html):,} chars)")


if __name__ == "__main__":
    main()
