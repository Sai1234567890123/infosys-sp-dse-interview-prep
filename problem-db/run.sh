#!/usr/bin/env bash
# Problem database: run everything in YOUR Google Cloud project, from Google Cloud Shell, in the problem-db folder.
#   bash run.sh PROJECT_ID setup          one time: APIs, bucket, BigQuery, image, job, problem list (no model cost)
#   bash run.sh PROJECT_ID pilot          40 top-priority problems, capped at $10, prints the real cost per problem
#   bash run.sh PROJECT_ID run MAX_USD    everything not done yet, stops when MAX_USD is spent (e.g. run 300)
#   bash run.sh PROJECT_ID status         how many are done, failed, and what it cost so far
#   bash run.sh PROJECT_ID export         load into BigQuery and write the voice coach files
# Optional: TIERS=A (only exam-relevant first)  SRC=cf or lc  TASKS=40  THREADS=4  REGION=asia-south1
# The Gemini key is the one the voice coach set up (secret voice-coach-gemini-key); it is never printed.
set -euo pipefail
PROJECT="${1:?Usage: bash run.sh PROJECT_ID setup|pilot|run MAX_USD|status|export}"
CMD="${2:-status}"
REGION="${REGION:-asia-south1}"
BUCKET="gs://${PROJECT}-problem-db"
OUT="$BUCKET/v1"
JOB=problem-db
IMAGE="$REGION-docker.pkg.dev/$PROJECT/problem-db/pipeline:latest"
TASKS="${TASKS:-40}"
THREADS="${THREADS:-4}"
TIERS="${TIERS:-A,B,C}"
SRC="${SRC:-cf,lc}"
MODEL="${MODEL:-gemini-4-hydrogen}"   # cheapest; retry failures with MODEL=gemini-4-argon RETRY_FAILED=1
USE_VERTEX="${USE_VERTEX:-1}"
VERTEX_LOCATION="${GOOGLE_CLOUD_LOCATION:-global}"
gcloud config set project "$PROJECT" >/dev/null
SA="$(gcloud projects describe "$PROJECT" --format='value(projectNumber)')-compute@developer.gserviceaccount.com"

execute() {  # execute TASKS ENVVARS ARGS
  gcloud run jobs execute "$JOB" --region "$REGION" --tasks "$1" --update-env-vars "$2" --args "$3" --wait
}

case "$CMD" in
setup)
  gcloud services enable run.googleapis.com cloudbuild.googleapis.com artifactregistry.googleapis.com \
    secretmanager.googleapis.com generativelanguage.googleapis.com apikeys.googleapis.com \
    aiplatform.googleapis.com storage.googleapis.com bigquery.googleapis.com
  gcloud projects add-iam-policy-binding "$PROJECT" --member="serviceAccount:$SA" \
    --role=roles/aiplatform.user --condition=None >/dev/null 2>&1 || true
  SECRET_FLAGS=()
  if [ "$USE_VERTEX" != "1" ]; then
    if ! gcloud secrets describe voice-coach-gemini-key >/dev/null 2>&1; then
      echo "==> Creating a Gemini API key straight into Secret Manager (same one the voice coach uses)"
      gcloud services api-keys describe voice-coach >/dev/null 2>&1 || \
        gcloud services api-keys create --key-id=voice-coach --display-name="voice-coach" \
          --api-target=service=generativelanguage.googleapis.com >/dev/null 2>&1
      gcloud services api-keys get-key-string voice-coach --format='value(keyString)' | \
        gcloud secrets create voice-coach-gemini-key --data-file=- --replication-policy=automatic
    fi
    gcloud secrets add-iam-policy-binding voice-coach-gemini-key --member="serviceAccount:$SA" \
      --role=roles/secretmanager.secretAccessor >/dev/null
    SECRET_FLAGS=(--set-secrets GEMINI_API_KEY=voice-coach-gemini-key:latest)
  fi
  gcloud storage buckets describe "$BUCKET" >/dev/null 2>&1 || \
    gcloud storage buckets create "$BUCKET" --location "$REGION" --uniform-bucket-level-access
  gcloud storage buckets add-iam-policy-binding "$BUCKET" --member="serviceAccount:$SA" \
    --role=roles/storage.objectAdmin >/dev/null
  bq --location "$REGION" show problem_db >/dev/null 2>&1 || bq --location "$REGION" mk -d problem_db
  gcloud artifacts repositories describe problem-db --location "$REGION" >/dev/null 2>&1 || \
    gcloud artifacts repositories create problem-db --repository-format docker --location "$REGION"
  echo "==> Building the image (about 3 minutes)"
  gcloud builds submit --tag "$IMAGE" .
  gcloud run jobs deploy "$JOB" --image "$IMAGE" --region "$REGION" --service-account "$SA" \
    --cpu 2 --memory 4Gi --task-timeout 24h --max-retries 1 --tasks 1 --parallelism 0 \
    ${SECRET_FLAGS[@]+"${SECRET_FLAGS[@]}"} \
    --set-env-vars "^@^OUT=$OUT@MODEL=$MODEL@THREADS=$THREADS@USE_VERTEX=$USE_VERTEX@GOOGLE_CLOUD_PROJECT=$PROJECT@GOOGLE_CLOUD_LOCATION=$VERTEX_LOCATION"
  echo "==> Building the problem list (Codeforces API + LeetCode) and importing the guide's existing problems"
  execute 1 "^@^SRC=$SRC" collect
  execute 1 "^@^SRC=$SRC" import-existing
  gcloud storage cat "$OUT/manifest.jsonl" | python3 -c "
import json,sys,collections
c=collections.Counter()
for l in sys.stdin:
    p=json.loads(l); c[(p['src'], 'already done' if p['existing'] else 'tier '+p['tier'])]+=1
for k in sorted(c): print('  %-3s %-14s %6d' % (k[0], k[1], c[k]))
print('  total', sum(c.values()))"
  echo "Setup done. Next: bash run.sh $PROJECT pilot";;
pilot)
  execute 2 "^@^LIMIT=40@MAX_USD=${3:-10}@TIERS=A@SRC=$SRC@MODEL=$MODEL@USE_VERTEX=$USE_VERTEX@GOOGLE_CLOUD_PROJECT=$PROJECT@GOOGLE_CLOUD_LOCATION=$VERTEX_LOCATION@RETRY_FAILED=${RETRY_FAILED:-0}" solve
  bash "$0" "$PROJECT" status;;
run)
  MAX="${3:?Give a budget in USD, e.g. bash run.sh $PROJECT run 300}"
  echo "==> Running $TASKS tasks x $THREADS threads, tiers $TIERS, stopping at \$$MAX"
  gcloud run jobs execute "$JOB" --region "$REGION" --tasks "$TASKS" \
    --update-env-vars "^@^MAX_USD=$MAX@TIERS=$TIERS@SRC=$SRC@MODEL=$MODEL@THREADS=$THREADS@USE_VERTEX=$USE_VERTEX@GOOGLE_CLOUD_PROJECT=$PROJECT@GOOGLE_CLOUD_LOCATION=$VERTEX_LOCATION@RETRY_FAILED=${RETRY_FAILED:-0}" --args solve --async
  echo "Started. Check progress any time with: bash run.sh $PROJECT status";;
status)
  gcloud storage ls "$OUT/runs/" >/dev/null 2>&1 || { echo "No runs yet."; exit 0; }
  gcloud storage cat "$OUT/runs/*.json" | python3 -c "
import json,sys,collections
dec=json.JSONDecoder(); s=sys.stdin.read(); i=0; c=collections.Counter(); usd=0; n=0
while i < len(s):
    while i < len(s) and s[i].isspace(): i+=1
    if i>=len(s): break
    o,i=dec.raw_decode(s,i); c.update(o['stats']); usd+=o['usd']; n+=1
solved=sum(v for k,v in c.items() if k in ('samples+stress','samples','stress'))
print('finished task runs:', n, ' model cost: \$%.2f' % usd)
for k,v in sorted(c.items()): print('  %-22s %6d' % (k,v))
if solved: print('cost per solved problem: \$%.3f' % (usd/solved))"
  gcloud run jobs executions list --job "$JOB" --region "$REGION" --limit 3;;
export)
  execute 1 "EXPORT=1" export
  bq --location "$REGION" load --replace --source_format NEWLINE_DELIMITED_JSON \
    problem_db.problems "$OUT/export/problems.jsonl" bq_schema.json
  mkdir -p voice_kb_extra && gcloud storage cp "$OUT/export/voice_kb_extra/*.jsonl" voice_kb_extra/
  bq query --use_legacy_sql=false 'SELECT src, status, COUNT(*) n FROM problem_db.problems GROUP BY 1,2 ORDER BY 1,2'
  echo "BigQuery table: $PROJECT.problem_db.problems. Voice coach files: $(pwd)/voice_kb_extra/";;
*) echo "Unknown command $CMD"; exit 1;;
esac
