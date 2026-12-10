#!/usr/bin/env bash
# Deploy the Amma tutor brain to Cloud Run in YOUR Google Cloud project.
# Run in Google Cloud Shell, from the amma-tutor/backend folder:
#     bash deploy.sh YOUR_PROJECT_ID
# Reuses the voice coach's Gemini key (Secret Manager) if it exists, otherwise creates one
# (never printed). Asks you for a passcode once; type the same passcode in the phone app.
# Costs nothing while idle (min-instances 0). Each reply is a fraction of a rupee.
set -euo pipefail
PROJECT="${1:-$(gcloud config get-value project 2>/dev/null)}"
REGION="${REGION:-asia-south1}"
SERVICE="${SERVICE:-amma-tutor}"
[ -n "$PROJECT" ] || { echo "Usage: bash deploy.sh YOUR_PROJECT_ID"; exit 1; }
gcloud config set project "$PROJECT" --quiet >/dev/null
echo "==> Project $PROJECT, region $REGION"
gcloud services enable run.googleapis.com cloudbuild.googleapis.com artifactregistry.googleapis.com \
  secretmanager.googleapis.com generativelanguage.googleapis.com apikeys.googleapis.com aiplatform.googleapis.com texttospeech.googleapis.com

secret_exists() { gcloud secrets describe "$1" >/dev/null 2>&1; }

KEY_SECRET="${KEY_SECRET:-voice-coach-gemini-key}"
if ! secret_exists "$KEY_SECRET"; then
  echo "==> Creating a Gemini API key limited to the Gemini API, stored only in Secret Manager"
  id="amma-tutor-$(date +%s)"
  gcloud services api-keys create --key-id="$id" --display-name="amma-tutor" \
    --api-target=service=generativelanguage.googleapis.com >/dev/null 2>&1
  key=$(gcloud services api-keys get-key-string "$id" --format='value(keyString)' 2>/dev/null)
  [ -n "$key" ] || { echo "Could not create the API key."; exit 1; }
  printf '%s' "$key" | gcloud secrets create "$KEY_SECRET" --data-file=- --replication-policy=automatic >/dev/null 2>&1
  unset key
fi

if [ "${RESET_PASSCODE:-0}" = "1" ] || ! secret_exists amma-tutor-passcode; then
  echo "==> Choose a passcode for the phone app (at least 6 characters, you type it once in the app)"
  read -r -s -p "Passcode: " PASS; echo
  [ ${#PASS} -ge 6 ] || { echo "Use at least 6 characters."; exit 1; }
  if secret_exists amma-tutor-passcode; then
    printf '%s' "$PASS" | gcloud secrets versions add amma-tutor-passcode --data-file=- >/dev/null
  else
    printf '%s' "$PASS" | gcloud secrets create amma-tutor-passcode --data-file=- --replication-policy=automatic >/dev/null
  fi
  unset PASS
fi

PNUM=$(gcloud projects describe "$PROJECT" --format='value(projectNumber)')
SA="${PNUM}-compute@developer.gserviceaccount.com"
# Vertex AI is tried first (same route the voice coach uses), the API key second
gcloud projects add-iam-policy-binding "$PROJECT" --member="serviceAccount:$SA" \
  --role=roles/aiplatform.user --condition=None >/dev/null 2>&1 || true
for s in "$KEY_SECRET" amma-tutor-passcode; do
  gcloud secrets add-iam-policy-binding "$s" --member="serviceAccount:$SA" \
    --role=roles/secretmanager.secretAccessor >/dev/null 2>&1 || true
done

echo "==> Building and deploying (2-4 minutes)"
gcloud run deploy "$SERVICE" --source . --region "$REGION" --quiet \
  --min-instances 0 --max-instances 2 --memory 512Mi --cpu 1 --timeout 60 \
  --set-secrets "GEMINI_API_KEY=${KEY_SECRET}:latest,APP_PASSCODE=amma-tutor-passcode:latest" \
  --set-env-vars "GOOGLE_CLOUD_PROJECT=$PROJECT,MODEL=${MODEL:-gemini-3.5-flash-lite},DAILY_LIMIT=${DAILY_LIMIT:-400}"

URL=$(gcloud run services describe "$SERVICE" --region "$REGION" --format='value(status.url)')
echo
echo "Deployed: $URL"
echo "The phone can't sign in to Google Cloud, so the service must accept calls without IAM"
echo "(the passcode still protects it). If you haven't yet, run once:"
echo "    gcloud run services update $SERVICE --region $REGION --no-invoker-iam-check"
echo "Then in the phone app: Settings (for son) -> Server URL = $URL , Passcode = what you typed."
echo "Check it: curl $URL/health"
echo "If Save and test shows an error: gcloud run services logs read $SERVICE --region $REGION --limit 30"
