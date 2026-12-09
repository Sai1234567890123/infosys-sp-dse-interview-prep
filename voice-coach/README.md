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

## Interview practice (follows Harkirat Singh's AI interviewer video)

**From my resume**
1. Drop your resume (PDF, or paste the text). It is stored in the private bucket (`resumes/`) and its text is extracted on the server.
2. Pick one of three:
   - **Roast my resume**: Neon gives a score and witty but useful roasts, each with a fix.
   - **Improve my resume**: line-by-line suggestions you can tick or untick, then export as PDF (print), Markdown or text.
     Neon never invents numbers; it leaves `[placeholders]` for you to fill.
   - **AI interview on my resume**: Neon plans 5 to 8 questions about your own projects (follow-ups and what a strong answer covers).
3. **Pre-check**: microphone level, a speaker test sound and an optional camera self-view (the video never leaves your device).
4. **Live interview** with Gemini 3.8 Live. The server hands out questions one at a time (`next_question`), so the
   interviewer can't get stuck or skip ahead. **Done answering** and **Next question** buttons are there if it ever waits.
5. **Feedback**: Neon grades the whole transcript (depth on own projects, fundamentals, trade-offs, ownership, communication),
   with a "stronger answer" for each question.

**Infosys DSA questions**: the same setup → check → live → report flow, with 1 to 3 questions from the 2026 papers and our database,
C++ in the code box and a rubric for understanding, approach, complexity, edge cases, coding and communication.

Turn-taking: in interviews the voice model waits longer through pauses (end-of-speech sensitivity low, 1.5 s of silence;
change it with `INTERVIEW_SILENCE_MS`).

### LiveKit interviewer (the Honu design from code100x/ai-interviewer-resume)

Resume interviews can run on the same architecture as Honu, rebuilt here on Google Cloud
(fresh code: the Honu repo has no license file, so nothing is copied from it):

```
browser (livekit-client) <-> LiveKit Cloud room <-> worker/interviewer.py (Cloud Run, always on)
                                                     Silero VAD + LiveKit turn detector
                                                     Google Speech-to-Text -> answer check -> Google Text-to-Speech
                                                     saves each answer to  /api/interviews/{id}/worker
```

- Questions are planned before the call (Neon, from the resume). The worker asks them in order and never improvises.
- End of an answer = a pause (1.15 to 3.2 s endpointing) + the turn detector + quick rules ("and then…" means keep listening,
  "next question" skips, "repeat that" repeats) + a Gemini check bounded at 2.2 s that says COMPLETE / IGNORE / REPEAT.
  If you start talking again during the check, both parts are kept together.
- Live captions (interim words replace each other in place; late packets are dropped by sequence number),
  **Finish answer** and **Repeat question** buttons (LiveKit RPCs, safe to double-click), Mute, and resync after a reconnect.
- Feedback uses the same Neon grading as the other interviews.

Set it up once (needs a free LiveKit Cloud project: cloud.livekit.io -> Settings -> API keys). You type the URL, key and
secret into Cloud Shell; they go straight to Secret Manager:

```
SETUP_LIVEKIT=1 bash deploy.sh PROJECT_ID
```

Later runs of `bash deploy.sh PROJECT_ID` reuse them. The worker runs as a second Cloud Run service
(`voice-coach-worker`, 1 vCPU, 2 GiB, always on so LiveKit can send it into rooms). Turn it off when you don't need it:
`SCALE_WORKER=0 bash deploy.sh PROJECT_ID`. Worker settings: `STT_MODEL`, `STT_LOCATION`, `TTS_VOICE`, `CHECK_MODEL`,
`MIN_PAUSE`, `MAX_PAUSE`, `CHECK_BUDGET`. Tests: `cd worker && python -m unittest test_worker.py`.

Records live in the private bucket `PROJECT-voice-coach-interviews`, mounted at `/data/interviews` (deploy.sh sets it up).
Locally they go to `/tmp/interviews` (`INTERVIEW_DIR`).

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
