# Problem database (Codeforces + LeetCode, C++ only)

A pipeline that runs in **your own Google Cloud project** and builds one database of coding problems. Each row has
a paraphrased statement, rating, patterns, topics, key idea, steps, complexity, dry run, a C++17 solution and test
cases. Every solution is compiled and run before it is stored.

## What each problem goes through

1. **List.** Codeforces' official API gives every problem with rating, tags and solve count. LeetCode's public
   GraphQL gives the full list. The open `neenza/leetcode-problems` dump and zerotrac's contest ratings are the
   fallback. Problems already in the study guide (about 4,300) and the LeetCode problems another thread is writing
   up are skipped (`pipeline/existing_ids.txt`). The guide's own copies are imported as they are.
2. **Priority tiers.** Tier A covers Codeforces problems rated 1200 to 2200 on exam topics (DP, greedy, binary
   search, graphs and so on) and LeetCode Medium/Hard problems. Tier B covers the other rated problems, and tier C
   covers the rest, including interactive ones. Tier P is LeetCode Premium, which has no public statement, so it
   is listed with its link only.
3. **Solve.** Gemini (`gemini-4-hydrogen` by default on Vertex AI `global`; `MODEL=gemini-4-argon RETRY_FAILED=1` re-tries the failures with the stronger model) reads the statement and returns its own paraphrase, the notes,
   the solution, a brute force, a random small-test generator, and a checker when several answers are valid.
4. **Test.** The container compiles everything with g++, runs the samples, then runs 150 random small tests
   comparing the solution with the brute force. When a test fails, the error goes back to the model, up to 3
   attempts. The result is `samples+stress`, `samples`, or `failed`, and failures are kept with the error.
5. **Store.** Each problem is saved as one JSON file in `gs://PROJECT-problem-db/v1/results/`. Runs can be
   stopped and resumed, because finished problems are never paid for twice. `export` loads everything into the
   BigQuery table `problem_db.problems` and writes `voice_kb_extra/problemdb_NN.jsonl` for the voice coach.

Original statements are only sent to the model. They are never stored. Hidden judge tests are not public, so the
stored tests are the samples plus up to 5 generated cases with the brute force's answers. The generator and brute
force are stored too, so you can make more.

## How to run it (Google Cloud Shell)

```bash
git clone https://github.com/Sai1234567890123/infosys-sp-dse-interview-prep.git
cd infosys-sp-dse-interview-prep && git checkout problem-db && cd problem-db
bash run.sh YOUR_PROJECT_ID setup        # no model cost. Prints how many problems are in each tier
bash run.sh YOUR_PROJECT_ID pilot        # 40 tier A problems, capped at $10. Shows the real cost per problem
TIERS=A bash run.sh YOUR_PROJECT_ID run 300    # exam-relevant problems first, stops at $300
bash run.sh YOUR_PROJECT_ID status       # progress and cost so far
bash run.sh YOUR_PROJECT_ID export       # BigQuery + voice coach files
```

By default `run.sh` uses Vertex AI at `GOOGLE_CLOUD_LOCATION=global` (`USE_VERTEX=1`) with the Cloud Run service account so Google Cloud credits apply directly; set `USE_VERTEX=0` to use the AI Studio key (`voice-coach-gemini-key` in Secret Manager). The budget is split evenly across tasks, and each task stops when its share is spent. Prices per model are in `pipeline/llm.py` (Hydrogen $1.50/$7.50, Neon $3/$15,
Argon and Carbon $4/$20 per million tokens) and can be overridden with `PRICE_IN_PER_M` and `PRICE_OUT_PER_M`.
Thinking tokens count as output. For a second safety net, add a
billing budget alert in the Cloud console.

## Test it without any cloud or model

```bash
pip install requests beautifulsoup4
python tests/test_local.py     # mock model: compile, samples, stress test, one retry, export
```

## Files

- `pipeline/main.py` has the `collect`, `solve`, `export` and `import-existing` commands.
- `pipeline/sources.py` handles the Codeforces API and statement pages, and the LeetCode list and statements.
- `pipeline/prompts.py` holds the solve and fix prompts, using the same pattern names as the study guide.
- `pipeline/runner.py` compiles the code and runs the samples and stress tests with time and memory limits.
- `pipeline/llm.py` is the Gemini REST client with cost tracking, a budget stop and retries.
- `bq_schema.json` is the BigQuery table schema, and `run.sh` is the Cloud Shell driver.
- `data/guide_kb.json.gz` holds the guide's existing ~4,300 problems (the voice coach's knowledge base).
