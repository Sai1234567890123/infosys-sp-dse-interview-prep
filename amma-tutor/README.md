# అమ్మ సహాయం (Amma tutor)

A Telugu voice helper and phone school for a mother who is new to smartphones. Built for a Poco C31
(Android 10, 4 GB, Helio G35), and works on any Android 8 or later phone.

## What it does
- **Floating అమ్మ button on every app.** She taps it and speaks Telugu, and it answers in Telugu. It can open apps, go Back or Home,
  **point at the button to tap** (a blinking yellow box, so she learns), or tap it for her when she says "నువ్వే చెయ్యి".
- **Lessons like Duolingo:** 24 lessons in 7 units (phone basics, calls, WhatsApp, typing, YouTube, spoken English, scam safety).
  Lessons have taps, real tasks checked on the phone ("open WhatsApp" and it notices when she does), quizzes,
  English speaking with a score, and typing. She gets XP and a daily streak, and lessons unlock one by one. A reminder comes at 11 AM.
- **Task mode:** "అబ్బాయికి వాట్సాప్‌లో 'భోజనం అయిందా' అని పంపు". The helper opens the app, finds the chat and types the message.
  It does one step at a time and reads the screen again after each one, for at most 8 steps. It **never presses Send/Call/Pay/Delete itself**:
  it lights that button up, and she checks the name and presses it. Tap the floating button to stop.
- **📷 Guided vision:** she takes a photo and asks in Telugu, for example "what is this", an expiry date, a medicine name, a bill, or "ఫ్రిజ్‌లో ఏముంది".
  It sends a photo instead of live video, so it costs about ₹0.1 per question and stays smooth on a 4 GB phone.
- **Gemini natural voice (optional):** Telugu in her dialect (standard, Telangana, Coastal/Godavari, Rayalaseema, Uttarandhra),
  4 voices to pick from, made with Gemini TTS (te-IN). In this mode Gemini also hears her voice directly, so any dialect or Telugu-English mix works.
  The phone's own free voice is the default, and it's also the fallback if the internet drops.
- **Long tasks:** up to 25 steps. It stops if the screen stops changing, and tells her what it's doing as it goes.
- **Reminders by voice:** "రాత్రి 8 కి BP మాత్ర గుర్తు చెయ్యి". It sends a notification and says it aloud twice, every day.
- **Family and SOS:** "అమ్మాయికి ఫోన్ చెయ్యి" opens the dialer with the number. Holding the అమ్మ button for 2 s, or saying
  "ఎమర్జెన్సీ", calls the first family number straight away.
- **Read aloud:** "చదివి వినిపించు" reads the screen with the phone's own voice, and nothing leaves the phone.
- **English practice mode:** she speaks English and it corrects her gently in Telugu.
- **Progress report** for family: Settings → Share progress on WhatsApp.

## How it's built, and why
| Part | Where it runs | Cost |
|---|---|---|
| Listening (Telugu / Indian English) | Phone, Google speech recognizer (offline once the Telugu pack is downloaded) | free |
| Talking | Phone, Google Telugu text-to-speech | free |
| Lessons, progress, simple commands (open app, back, home, time, volume) | Phone, no internet | free |
| Brain for free questions and screen guidance | `backend/` on Cloud Run with `gemini-3.5-flash-lite` | about ₹0.1 per reply, ₹0 when idle |

An on-phone LLM is too slow and too weak in Telugu on a Helio G35 with 4 GB. A self-hosted GPU model running 24/7 costs
about ₹1,300+ a day. Gemini Live audio costs about $1.38 per hour of talking. So the phone does the voice, and a cheap text model does the thinking.

## Install on her phone
1. On the phone, open `https://github.com/Sai1234567890123/infosys-sp-dse-interview-prep/releases/tag/amma-tutor-latest`
   and tap **amma-tutor.apk**. Allow "install unknown apps" for Chrome when asked. On MIUI, turn off "Scan apps"
   if it blocks the install.
2. Open the app. Allow the microphone.
3. Tap **⚙ Settings for son**:
   - **Open Accessibility settings** → అమ్మ సహాయం → On. The floating button appears.
   - **Autostart** → On. **App info → Battery saver → No restrictions**. In Recents, lock the app's card.
   - **Install Telugu voice** if it says not installed. In the Google app → Settings → Voice → Offline speech recognition, download Telugu.
   - Fill in the server URL and passcode (next section), then tap **Save and test**.

## Deploy the brain (once, in Cloud Shell)
```bash
git clone https://github.com/Sai1234567890123/infosys-sp-dse-interview-prep && cd infosys-sp-dse-interview-prep
git checkout amma-tutor && cd amma-tutor/backend
bash deploy.sh project-12cc4aa5-86b0-4f15-be6
gcloud run services update amma-tutor --region asia-south1 --no-invoker-iam-check   # the phone can't sign in to GCP; the passcode protects it
```
It reuses the voice coach's Gemini key from Secret Manager, and asks you for a passcode (type the same one in the app).
`DAILY_LIMIT` (default 400 replies a day) caps spending. Change it with `DAILY_LIMIT=200 bash deploy.sh ...`.

## Test the brain without a phone
In Cloud Shell, from `amma-tutor/backend`, run `python3 test_brain.py https://amma-tutor-3rpiqnhwdq-el.a.run.app`.
It runs a Meesho search task and a WhatsApp message task on fake screens, and checks the AI never presses Buy or Send by itself.
On the phone, Settings → "Last task steps" shows what the helper saw and did at each step.

## Safety and privacy
- The screen is read **only when she presses the button**. In WhatsApp, SMS, Gmail and other chat apps, only button names are sent, never message text.
- It never reads password fields. It hides itself and refuses to work in payment, UPI and bank apps (PhonePe, GPay, Paytm, BHIM, bank apps).
- The AI is told to never help with OTPs, PINs or money, and to warn her about scams.
- Play Store doesn't allow accessibility apps like this, so it is installed as an APK. Only install builds from this repo's release.

## Develop
- Android: `amma-tutor/android` (Kotlin, no libraries). GitHub Actions builds the APK on every push (`.github/workflows/amma-tutor-apk.yml`).
- Course: edit `make_lessons.py`, then run `python3 make_lessons.py android/app/src/main/assets/lessons.json`.
- Backend: `cd backend && MOCK=1 uvicorn main:app` runs it without a key.
