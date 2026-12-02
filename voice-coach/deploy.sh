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
  secretmanager.googleapis.com generativelanguage.googleapis.com apikeys.googleapis.com aiplatform.googleapis.com

secret_exists() { gcloud secrets describe "$1" >/dev/null 2>&1; }

if ! secret_exists voice-coach-gemini-key; then
  echo "==> Creating a Gemini API key limited to the Gemini API, stored only in Secret Manager"
  gcloud services api-keys describe voice-coach >/dev/null 2>&1 || \
    gcloud services api-keys create --key-id=voice-coach --display-name="voice-coach" \
      --api-target=service=generativelanguage.googleapis.com >/dev/null
  gcloud services api-keys get-key-string voice-coach --format='value(keyString)' | \
    gcloud secrets create voice-coach-gemini-key --data-file=- --replication-policy=automatic
fi

if ! secret_exists voice-coach-passcode; then
  echo "==> Choose a passcode for the web page (you type it on the page; nobody else can use your credits)"
  read -r -s -p "Passcode: " PASS; echo
  [ ${#PASS} -ge 6 ] || { echo "Use at least 6 characters."; exit 1; }
  printf '%s' "$PASS" | gcloud secrets create voice-coach-passcode --data-file=- --replication-policy=automatic
fi

SA="$(gcloud projects describe "$PROJECT" --format='value(projectNumber)')-compute@developer.gserviceaccount.com"
for s in voice-coach-gemini-key voice-coach-passcode; do
  gcloud secrets add-iam-policy-binding "$s" --member="serviceAccount:$SA" \
    --role=roles/secretmanager.secretAccessor >/dev/null
done
gcloud projects add-iam-policy-binding "$PROJECT" --member="serviceAccount:$SA" \
  --role=roles/aiplatform.user --condition=None >/dev/null || true

# Add the 20,000-problem database export if the problem-db job has produced one
EXPORT="gs://${PROJECT}-problem-db/v1/export/voice_kb_extra"
if gcloud storage ls "$EXPORT/" >/dev/null 2>&1; then
  echo "==> Adding the problem database export from $EXPORT"
  TMP=$(mktemp -d)
  gcloud storage cp "$EXPORT/*" "$TMP/" >/dev/null
  cp data/kb.json.gz "$TMP/kb_base.json.gz"
  python3 ingest.py --base "$TMP/kb_base.json.gz" --extra-dir "$TMP" --out data/kb.json.gz
fi

echo "==> Building and deploying (3 to 5 minutes)"
gcloud run deploy "$SERVICE" --source . --region "$REGION" --allow-unauthenticated \
  --memory 1Gi --cpu 1 --timeout 3600 --session-affinity --min-instances 0 --max-instances 2 \
  --set-secrets GEMINI_API_KEY=voice-coach-gemini-key:latest,APP_PASSCODE=voice-coach-passcode:latest \
  --set-env-vars GOOGLE_CLOUD_PROJECT="$PROJECT",LIVE_MODELS="${LIVE_MODELS:-gemini-3.8-live,gemini-3.8-live-extended-thinking}",NEON_MODEL="${NEON_MODEL:-gemini-4-neon}"

URL=$(gcloud run services describe "$SERVICE" --region "$REGION" --format='value(status.url)')
echo
echo "Done. Open $URL , type your passcode, press 'Check models', then 'Start talking'."
