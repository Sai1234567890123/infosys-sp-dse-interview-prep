#!/usr/bin/env bash
# Deploy the voice coach to Cloud Run in YOUR Google Cloud project.
# Run this in Google Cloud Shell (shell.cloud.google.com), from the voice-coach folder:
#     bash deploy.sh YOUR_PROJECT_ID
# It creates a Gemini API key straight into Secret Manager (the key is never printed),
# asks you to choose a passcode, and deploys. Re-running it updates the app.
set -euo pipefail
PROJECT="${1:-$(gcloud config get-value project 2>/dev/null)}"
REGION="${REGION:-asia-south1}"          # Mumbai; change with REGION=... bash deploy.sh
SERVICE="${SERVICE:-voice-coach}"
[ -n "$PROJECT" ] || { echo "Usage: bash deploy.sh YOUR_PROJECT_ID"; exit 1; }
if [ "$PROJECT" = "YOUR_PROJECT_ID" ] || ! gcloud projects describe "$PROJECT" >/dev/null 2>&1; then
  echo "Project '$PROJECT' not found. Your projects (use the PROJECT_ID column):"
  gcloud projects list --format="table(projectId,name)"
  echo "Then run: bash deploy.sh PROJECT_ID"
  exit 1
fi
gcloud config set project "$PROJECT" --quiet >/dev/null
echo "==> Project $PROJECT, region $REGION"

echo "==> Turning on the APIs (first time takes a minute)"
gcloud services enable run.googleapis.com cloudbuild.googleapis.com artifactregistry.googleapis.com \
  secretmanager.googleapis.com generativelanguage.googleapis.com apikeys.googleapis.com aiplatform.googleapis.com \
  speech.googleapis.com texttospeech.googleapis.com

secret_exists() { gcloud secrets describe "$1" >/dev/null 2>&1; }

new_key() {  # creates a Gemini-only API key and stores it as a new secret version, never printing it
  local id="voice-coach-$(date +%s)"
  gcloud services api-keys create --key-id="$id" --display-name="voice-coach" \
    --api-target=service=generativelanguage.googleapis.com >/dev/null 2>&1
  local key; key=$(gcloud services api-keys get-key-string "$id" --format='value(keyString)' 2>/dev/null)
  [ -n "$key" ] || { echo "Could not create the API key."; exit 1; }
  if secret_exists voice-coach-gemini-key; then
    printf '%s' "$key" | gcloud secrets versions add voice-coach-gemini-key --data-file=- >/dev/null 2>&1
  else
    printf '%s' "$key" | gcloud secrets create voice-coach-gemini-key --data-file=- --replication-policy=automatic >/dev/null 2>&1
  fi
  echo "    key $id stored in Secret Manager"
}

if [ "${ROTATE_KEY:-0}" = "1" ]; then
  echo "==> Replacing the Gemini API key (old keys named voice-coach* are deleted)"
  for k in $(gcloud services api-keys list --filter='displayName=voice-coach' --format='value(name)' 2>/dev/null); do
    gcloud services api-keys delete "$k" --quiet >/dev/null 2>&1 || true
  done
  new_key
elif ! secret_exists voice-coach-gemini-key; then
  echo "==> Creating a Gemini API key limited to the Gemini API, stored only in Secret Manager"
  new_key
fi

if [ "${RESET_PASSCODE:-0}" = "1" ] || ! secret_exists voice-coach-passcode; then
  echo "==> Choose a passcode for the web page (you type it on the page; nobody else can use your credits)"
  read -r -s -p "Passcode: " PASS; echo
  [ ${#PASS} -ge 6 ] || { echo "Use at least 6 characters."; exit 1; }
  if secret_exists voice-coach-passcode; then
    printf '%s' "$PASS" | gcloud secrets versions add voice-coach-passcode --data-file=- >/dev/null
  else
    printf '%s' "$PASS" | gcloud secrets create voice-coach-passcode --data-file=- --replication-policy=automatic >/dev/null
  fi
  echo "    passcode saved"
fi

# LiveKit interviewer (Honu design). Needs a free LiveKit Cloud project: cloud.livekit.io -> Settings -> API keys.
# Run once with SETUP_LIVEKIT=1 bash deploy.sh PROJECT to type the URL, key and secret here (never paste them in chat).
put_secret() {  # name value
  if secret_exists "$1"; then printf '%s' "$2" | gcloud secrets versions add "$1" --data-file=- >/dev/null
  else printf '%s' "$2" | gcloud secrets create "$1" --data-file=- --replication-policy=automatic >/dev/null; fi
}
if [ "${SETUP_LIVEKIT:-0}" = "1" ]; then
  echo "==> LiveKit Cloud settings (from cloud.livekit.io -> your project -> Settings -> API keys)"
  read -r -p "LiveKit URL (wss://....livekit.cloud): " LK_URL_IN
  read -r -s -p "API key: " LK_KEY_IN; echo
  read -r -s -p "API secret: " LK_SECRET_IN; echo
  case "$LK_URL_IN" in wss://*) ;; *) echo "The URL must start with wss://"; exit 1;; esac
  [ -n "$LK_KEY_IN" ] && [ -n "$LK_SECRET_IN" ] || { echo "Key and secret are required."; exit 1; }
  put_secret voice-coach-livekit-url "$LK_URL_IN"
  put_secret voice-coach-livekit-key "$LK_KEY_IN"
  put_secret voice-coach-livekit-secret "$LK_SECRET_IN"
  unset LK_KEY_IN LK_SECRET_IN
  echo "    saved in Secret Manager"
fi
LIVEKIT=0
if [ "${SKIP_LIVEKIT:-0}" != "1" ] && secret_exists voice-coach-livekit-url && secret_exists voice-coach-livekit-key \
   && secret_exists voice-coach-livekit-secret; then
  LIVEKIT=1
fi

SA="$(gcloud projects describe "$PROJECT" --format='value(projectNumber)')-compute@developer.gserviceaccount.com"
SECRETS_LIST="voice-coach-gemini-key voice-coach-passcode"
[ "$LIVEKIT" = 1 ] && SECRETS_LIST="$SECRETS_LIST voice-coach-livekit-url voice-coach-livekit-key voice-coach-livekit-secret"
for s in $SECRETS_LIST; do
  gcloud secrets add-iam-policy-binding "$s" --member="serviceAccount:$SA" \
    --role=roles/secretmanager.secretAccessor >/dev/null
done
# the default compute account also builds the container (source deploys), so it needs the builder role
for role in roles/aiplatform.user roles/speech.client roles/serviceusage.serviceUsageConsumer roles/run.builder roles/storage.objectViewer roles/artifactregistry.writer roles/logging.logWriter; do
  gcloud projects add-iam-policy-binding "$PROJECT" --member="serviceAccount:$SA" \
    --role="$role" --condition=None >/dev/null 2>&1 || echo "    could not grant $role (ask the project owner)"
done
sleep 20  # IAM changes take a few seconds to apply

# Add the 20,000-problem database export if the problem-db job has produced one
EXPORT="gs://${PROJECT}-problem-db/v1/export/voice_kb_extra"
if gcloud storage ls "$EXPORT/" >/dev/null 2>&1; then
  echo "==> Adding the problem database export from $EXPORT"
  TMP=$(mktemp -d)
  gcloud storage cp "$EXPORT/*" "$TMP/" >/dev/null
  cp data/kb.json.gz "$TMP/kb_base.json.gz"
  python3 ingest.py --base "$TMP/kb_base.json.gz" --extra-dir "$TMP" --out data/kb.json.gz
fi

USE_VERTEX="${USE_VERTEX:-1}"
LIVE_LOC="${GOOGLE_CLOUD_LOCATION:-us-central1}"
NEON_LOC="${NEON_LOCATION:-global}"
LIVE_M="${LIVE_MODELS:-gemini-3.8-live,gemini-live-2.5-flash-native-audio}"
NEON_M="${NEON_MODEL:-gemini-4-argon}"

if [ -d "../infosys-prep/website" ]; then
  echo "==> Staging full Prep Guide website into guide/ (/guide)"
  mkdir -p guide
  rm -f guide/*.html guide/*.json
  cp ../infosys-prep/website/index.html guide/
  cp ../infosys-prep/website/cloud_db*.json guide/ 2>/dev/null || true
fi

# Mock interview records (transcripts and reports) live in a Cloud Storage bucket mounted into the
# service, so your interview history survives restarts. Only the service account can read it.
IV_BUCKET="${IV_BUCKET:-${PROJECT}-voice-coach-interviews}"
if ! gcloud storage buckets describe "gs://$IV_BUCKET" >/dev/null 2>&1; then
  echo "==> Creating private bucket gs://$IV_BUCKET for interview history"
  gcloud storage buckets create "gs://$IV_BUCKET" --location="$REGION" --uniform-bucket-level-access \
    --public-access-prevention >/dev/null
fi
gcloud storage buckets add-iam-policy-binding "gs://$IV_BUCKET" --member="serviceAccount:$SA" \
  --role=roles/storage.objectAdmin >/dev/null 2>&1 || echo "    could not grant bucket access (ask the project owner)"
VOLUME_FLAGS=()
if ! gcloud run services describe "$SERVICE" --region "$REGION" --format=json 2>/dev/null | grep -q '"name": "interviews"'; then
  VOLUME_FLAGS=(--add-volume "name=interviews,type=cloud-storage,bucket=$IV_BUCKET" \
                --add-volume-mount "volume=interviews,mount-path=/data/interviews")
fi

SECRET_FLAGS="GEMINI_API_KEY=voice-coach-gemini-key:latest,APP_PASSCODE=voice-coach-passcode:latest"
LK_SECRETS="LIVEKIT_URL=voice-coach-livekit-url:latest,LIVEKIT_API_KEY=voice-coach-livekit-key:latest,LIVEKIT_API_SECRET=voice-coach-livekit-secret:latest"
[ "$LIVEKIT" = 1 ] && SECRET_FLAGS="$SECRET_FLAGS,$LK_SECRETS"

echo "==> Building and deploying (3 to 5 minutes)"
gcloud run deploy "$SERVICE" --source . --region "$REGION" --allow-unauthenticated --quiet \
  --memory 1Gi --cpu 1 --timeout 3600 --session-affinity --min-instances 0 --max-instances 2 \
  --execution-environment gen2 "${VOLUME_FLAGS[@]}" \
  --set-secrets "$SECRET_FLAGS" \
  --set-env-vars "^@^GOOGLE_CLOUD_PROJECT=$PROJECT@USE_VERTEX=$USE_VERTEX@GOOGLE_CLOUD_LOCATION=$LIVE_LOC@NEON_LOCATION=$NEON_LOC@LIVE_MODELS=$LIVE_M@NEON_MODEL=$NEON_M@INTERVIEW_DIR=/data/interviews"

URL=$(gcloud run services describe "$SERVICE" --region "$REGION" --format='value(status.url)')

if [ "$LIVEKIT" = 1 ]; then
  # The worker keeps a connection open to LiveKit Cloud and waits to be sent into interview rooms, so it must
  # stay running (min 1 instance, CPU always on). Stop it when you're done: SCALE_WORKER=0 bash deploy.sh ...
  WORKER_MIN="${SCALE_WORKER:-1}"
  echo "==> Building and deploying the LiveKit interviewer worker (5 to 8 minutes the first time)"
  gcloud run deploy "$SERVICE-worker" --source worker --region "$REGION" --no-allow-unauthenticated --quiet \
    --memory 2Gi --cpu 1 --no-cpu-throttling --min-instances "$WORKER_MIN" --max-instances 1 --port 8081 \
    --execution-environment gen2 --set-secrets "$LK_SECRETS" \
    --set-env-vars "^@^VC_API_URL=$URL@GOOGLE_CLOUD_PROJECT=$PROJECT@GOOGLE_CLOUD_LOCATION=$NEON_LOC@STT_LOCATION=${STT_LOCATION:-global}@CHECK_MODEL=${CHECK_MODEL:-gemini-3.8-flash}@CHECK_LOCATION=${CHECK_LOCATION:-global}@TTS_VOICE=${TTS_VOICE:-en-IN-Chirp3-HD-Charon}"
  echo "    worker running with min instances $WORKER_MIN"
else
  echo "==> LiveKit interviewer not set up (run SETUP_LIVEKIT=1 bash deploy.sh $PROJECT to add it)"
fi
echo
echo "Done. Open $URL , type your passcode, press 'Check models', then 'Start talking' or set up a mock interview."
