# Infosys SP/DSE voice coach

A live voice coach for the Infosys SP/DSE coding test. You talk to it and it talks back. It looks up our
question database (about 4,200 problems: the 945 Infosys sheet questions, 207 from the 2026 papers,
1,120 CF DP, CF greedy, the Kumar K sheets and 804 LeetCode problems), explains the approach, and asks
you questions to check that you understood. It also points out the weak spots in your reasoning, and
shows the notes and tested C++ on screen.

- **Voice:** Gemini 3.8 Live (or 3.8 Live Extended Thinking, which reasons more but answers slower).
- **Coding brain:** Gemini 4 Neon. The voice model hands it hard problems, full solutions and code
  reviews, then explains the answer out loud.
- **Retrieval, not retraining:** the model searches the database through tool calls on every question,
  so new questions show up as soon as you re-run the ingest.

## Features

- Three modes. **Coach** asks one question at a time, judges your answer and gives hints step by step.
  **Explain** gives the full answer straight away. **Mock interview** quizzes you and scores you out of 10.
- Speed: Live, 1.5x, 2x, 3x, 4x and 5x. Speech is time-stretched so the pitch stays natural.
- Interrupt by talking. Hold-to-talk with Space if you aren't using headphones.
- Search all problems on the page, open any one, and press **Coach me on this**.
- Paste your C++ and press **Review my code**. Neon finds the bugs and the voice explains them.
- Session resumption, so long sessions reconnect on their own.
- **Check models** shows whether Neon and each voice model work with your key.

## Full mock interview (Start interview panel)

The flow follows the design of Harkirat Singh's open source `ai-interviewer` (code100x):

1. **Setup**: pick SP or DSE, level, 1 to 3 questions, time limit, topics and a short note about you.
   The server picks questions (2026 papers first) and saves an interview record (status `pre`).
2. **Live call**: the voice interviewer greets you, shows only the statement, asks you to restate it,
   probes your approach and complexity, gives at most 3 hints, and reads your C++ from the code box.
   The server saves the transcript, code and hints as the call goes on (status `in_progress`).
3. **End**: press End (or the interviewer ends when time is up). Neon grades the whole transcript
   against a fixed rubric and returns a JSON report: score, verdict, per-question outcome, strengths,
   improvements and practice problems from the KB (status `done`).
4. **History**: past interviews and their reports are listed under the panel.

On Cloud Run the records live in a private bucket `PROJECT-voice-coach-interviews`, mounted at
`/data/interviews` (deploy.sh sets this up). Locally they go to `/tmp/interviews` (`INTERVIEW_DIR`).

## Deploy to your Google Cloud project (about 10 minutes)

1. Open [Cloud Shell](https://shell.cloud.google.com) in the project that has your credits.
2. Run:
   ```bash
   git clone https://github.com/Sai1234567890123/infosys-sp-dse-interview-prep
   cd infosys-sp-dse-interview-prep/voice-coach
   bash deploy.sh YOUR_PROJECT_ID
   ```
3. The script turns on the APIs it needs and creates a Gemini API key that only works for the Gemini
   API. It saves the key straight into Secret Manager, so the key is never shown or copied anywhere.
   It then asks you to pick a passcode for the page and deploys to Cloud Run in Mumbai (asia-south1).
4. Open the URL it prints, enter your passcode, press **Check models**, then **Start talking** (allow
   the microphone).

Billing: usage is charged to the project's billing account. Check under **Billing → Credits** that your
credits cover the Gemini API. Rough cost: Neon is $3 per million input tokens and $15 per million output
tokens. Cloud Run scales to zero when you aren't using it.

If **Check models** says a model isn't available, redeploy with another one, for example
`LIVE_MODELS=gemini-3.8-live NEON_MODEL=gemini-4-neon bash deploy.sh YOUR_PROJECT_ID`.

To use Vertex AI with the service account instead of an API key (if your project has access to these
models on Vertex), set `USE_VERTEX=1` and `GOOGLE_CLOUD_LOCATION` on the Cloud Run service.

## Add new questions

```bash
python ingest.py --src /path/to/infosys-prep   # rebuilds data/kb.json.gz
```

It reads the guide website's embedded data, `2026_questions/web_2026_data.json`, the pattern playbook,
`leetcode/web_lc_data.json`, and anything in `voice_kb_extra/`: `*.jsonl` files (one problem per line,
using the field names `id, title, url, rating, patterns, topics, brief, statement, sample, key_idea,
steps, complexity, dry_run, cpp, notes`) and `*.md` notes (split by heading). Commit the new
`data/kb.json.gz`, then run `deploy.sh` again.

## Run on your own computer

```bash
pip install -r requirements.txt
cd server
GEMINI_API_KEY=... APP_PASSCODE=pick-one uvicorn main:app --port 8080   # real models
MOCK_LIVE=1 uvicorn main:app --port 8080                                # fake model, no key needed
```

Then open http://localhost:8080.

## Files

- `ingest.py`: builds `data/kb.json.gz` from the prep data.
- `server/main.py`: FastAPI server, the Gemini Live session, tool calls and Neon.
- `server/prompts.py`: the coach's instructions (modes, shortcut table, exam tactics, C++ habits) and tools.
- `server/kb.py`: BM25 search over problems and playbook sections.
- `server/mock_live.py`: fake model for testing.
- `web/`: the page, including the mic capture and the speed-control audio worklets.

Use it for practice and review. Don't use it during a proctored exam.
