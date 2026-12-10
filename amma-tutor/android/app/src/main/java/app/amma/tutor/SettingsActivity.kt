package app.amma.tutor

import android.app.Activity
import android.app.AlertDialog
import android.content.ComponentName
import android.content.Intent
import android.net.Uri
import android.os.Bundle
import android.provider.Settings
import android.speech.tts.TextToSpeech
import android.text.InputType
import android.widget.EditText
import org.json.JSONObject
import java.net.HttpURLConnection
import java.net.URL

/** For her son or daughter: server, helper permission, Telugu voice, MIUI battery, progress report. */
class SettingsActivity : Activity() {
    override fun onCreate(s: Bundle?) {
        super.onCreate(s)
        Store.init(this); Lessons.load(this); Speaker.init(this)
        val root = column()
        root.addView(label("Settings (for son / daughter)", 26f, C.orange, bold = true))

        root.addView(label("1. Turn on the helper (floating అమ్మ button)", 20f, C.ink, bold = true))
        root.addView(label("Accessibility → Downloaded/Installed services → అమ్మ సహాయం → On. " +
            "If Android 13+ says 'restricted setting', open App info → ⋮ → Allow restricted settings first.", 16f, C.grey))
        root.addView(bigButton(if (helperOn(this)) "Helper is ON ✅ (open settings)" else "Open Accessibility settings", C.blue, 18f) {
            startActivity(Intent(Settings.ACTION_ACCESSIBILITY_SETTINGS))
        })

        root.addView(label("2. Keep it running 24/7 on MIUI", 20f, C.ink, bold = true))
        root.addView(label("Turn on Autostart, and set Battery saver to 'No restrictions'. Also lock the app in Recents (pull its card down) so MIUI doesn't kill it.", 16f, C.grey))
        root.addView(bigButton("Autostart (MIUI)", C.blue, 18f) {
            val i = Intent().setComponent(ComponentName("com.miui.securitycenter", "com.miui.permcenter.autostart.AutoStartManagementActivity"))
            try { startActivity(i) } catch (_: Exception) { appInfo() }
        })
        root.addView(bigButton("App info → Battery saver → No restrictions", C.blue, 18f) { appInfo() })

        root.addView(label("3. Telugu voice and speech", 20f, C.ink, bold = true))
        root.addView(label("Telugu voice: ${if (Speaker.teluguOk) "ready ✅" else "not installed — tap below and install Telugu in Google Speech Services"}.\n" +
            "For offline listening: Google app → Settings → Voice → Offline speech recognition → download Telugu (and English India).", 16f, C.grey))
        root.addView(bigButton("Install Telugu voice", C.blue, 18f) {
            try { startActivity(Intent(TextToSpeech.Engine.ACTION_INSTALL_TTS_DATA)) } catch (_: Exception) {}
        })
        root.addView(bigButton("Test voice", C.blue, 18f) { Speaker.say("నమస్కారం అమ్మా. నేను మీ సహాయకుడిని.") })

        root.addView(label("4. Online AI (Cloud Run server from deploy.sh)", 20f, C.ink, bold = true))
        val url = EditText(this).apply { setText(Store.serverUrl); hint = "https://amma-tutor-xxxx.a.run.app"; inputType = InputType.TYPE_TEXT_VARIATION_URI; textSize = 16f }
        val pass = EditText(this).apply { setText(Store.passcode); hint = "Passcode"; inputType = InputType.TYPE_CLASS_TEXT or InputType.TYPE_TEXT_VARIATION_PASSWORD; textSize = 16f }
        root.addView(url); root.addView(pass)
        val result = label("", 16f, C.grey)
        root.addView(bigButton("Save and test", C.green, 18f) {
            Store.serverUrl = url.text.toString(); Store.passcode = pass.text.toString()
            result.text = "Testing..."
            Thread {
                val msg = try {
                    val c = URL(Store.serverUrl + "/chat").openConnection() as HttpURLConnection
                    c.requestMethod = "POST"; c.doOutput = true; c.connectTimeout = 15000; c.readTimeout = 30000
                    c.setRequestProperty("Content-Type", "application/json; charset=utf-8")
                    c.setRequestProperty("X-Passcode", Store.passcode)
                    c.outputStream.use { it.write(JSONObject().put("text", "నమస్కారం").toString().toByteArray()) }
                    when (c.responseCode) {
                        200 -> {
                            val o = JSONObject(c.inputStream.bufferedReader().readText())
                            val err = o.optString("error")
                            if (err.isNotEmpty()) "Server reached, but the AI call failed ❌\n$err\n\nIn Cloud Shell: gcloud run services logs read amma-tutor --region asia-south1 --limit 30"
                            else "OK ✅ AI works (${o.optString("model")} via ${o.optString("route")})\n" + o.optString("say")
                        }
                        401 -> "Wrong passcode ❌"
                        403 -> "403: run the --no-invoker-iam-check command that deploy.sh printed"
                        else -> "Server error ${c.responseCode}"
                    }
                } catch (e: Exception) { "Can't reach server: ${e.message}" }
                mainHandler.post { result.text = msg }
            }.start()
        })
        root.addView(result)

        root.addView(label("5. Voice: phone or Gemini natural Telugu", 20f, C.ink, bold = true))
        root.addView(label("Phone voice: free, works offline. Gemini voice: natural Telugu in her dialect, and Gemini hears " +
            "her directly (any dialect, Telugu-English mix). About ₹1 a minute of speech; lesson lines are cached.", 16f, C.grey))
        val modeBtn = bigButton("", C.purple, 18f) {}
        fun showMode() { modeBtn.text = if (Store.voiceMode == "cloud") "Voice: Gemini natural ✅ (tap for phone voice)" else "Voice: phone (free) ✅ (tap for Gemini)" }
        modeBtn.setOnClickListener { Store.voiceMode = if (Store.voiceMode == "cloud") "phone" else "cloud"; showMode() }
        showMode(); root.addView(modeBtn)
        val dialects = linkedMapOf("standard" to "సాధారణ తెలుగు", "telangana" to "తెలంగాణ", "coastal" to "కోస్తా / గోదావరి",
            "rayalaseema" to "రాయలసీమ", "uttarandhra" to "ఉత్తరాంధ్ర")
        val dialectBtn = bigButton("", C.purple, 18f) {}
        fun showDialect() { dialectBtn.text = "Dialect: ${dialects[Store.dialect] ?: Store.dialect} (tap to change)" }
        dialectBtn.setOnClickListener {
            val keys = dialects.keys.toList(); Store.dialect = keys[(keys.indexOf(Store.dialect) + 1) % keys.size]; showDialect()
        }
        showDialect(); root.addView(dialectBtn)
        val voices = linkedMapOf("female" to "Female (Kore)", "female2" to "Female 2 (Aoede)", "male" to "Male (Charon)", "male2" to "Male 2 (Puck)")
        val voiceBtn = bigButton("", C.purple, 18f) {}
        fun showVoice() { voiceBtn.text = "Gemini voice: ${voices[Store.voiceName]} (tap to change)" }
        voiceBtn.setOnClickListener {
            val keys = voices.keys.toList(); Store.voiceName = keys[(keys.indexOf(Store.voiceName) + 1) % keys.size]; showVoice()
        }
        showVoice(); root.addView(voiceBtn)
        root.addView(bigButton("Hear it", C.blue, 18f) {
            Speaker.stop(); Speaker.say("నమస్కారం అమ్మా. ఈ రోజు మనం వాట్సాప్‌లో మెసేజ్ ఎలా పంపాలో నేర్చుకుందాం.")
        })

        root.addView(label("6. Family numbers (for 'అబ్బాయికి ఫోన్ చెయ్యి' and SOS)", 20f, C.ink, bold = true))
        root.addView(label("First one is the SOS number: hold the floating అమ్మ button for 2 seconds, or she says 'ఎమర్జెన్సీ', and it calls them straight away.", 16f, C.grey))
        val fam = Store.family
        val rows = (0 until 3).map { i ->
            val name = EditText(this).apply { hint = "Name she uses, e.g. అబ్బాయి"; setText(fam.getOrNull(i)?.first ?: ""); textSize = 16f }
            val num = EditText(this).apply { hint = "Phone number"; inputType = InputType.TYPE_CLASS_PHONE; setText(fam.getOrNull(i)?.second ?: ""); textSize = 16f }
            root.addView(name); root.addView(num); name to num
        }
        root.addView(bigButton("Save family numbers", C.green, 18f) {
            Store.family = rows.map { it.first.text.toString() to it.second.text.toString().filter { c -> c.isDigit() || c == '+' } }
                .filter { it.first.isNotBlank() && it.second.length >= 6 }
            if (Store.family.isNotEmpty()) requestPermissions(arrayOf(android.Manifest.permission.CALL_PHONE), 3)
            Speaker.say("సరే, నంబర్లు పెట్టాను.")
        })

        root.addView(label("7. Reminders she set by voice", 20f, C.ink, bold = true))
        val rem = Reminders.all()
        root.addView(card(if (rem.isEmpty()) "None yet. She can say: 'రాత్రి 8 కి BP మాత్ర గుర్తు చెయ్యి'."
            else rem.joinToString("\n") { "%02d:%02d  %s%s".format(it.hour, it.minute, it.text, if (it.daily) "  (daily)" else "") }, size = 15f))
        root.addView(bigButton("Delete all reminders", C.red, 16f) { Reminders.clear(this); recreate() })

        root.addView(label("8. Progress", 20f, C.ink, bold = true))
        root.addView(card(Store.report(), size = 15f))
        root.addView(bigButton("Share progress on WhatsApp", C.green, 18f) {
            val i = Intent(Intent.ACTION_SEND).setType("text/plain").putExtra(Intent.EXTRA_TEXT, Store.report())
            startActivity(Intent.createChooser(i, "Share"))
        })
        root.addView(bigButton("Reset progress", C.red, 16f) {
            AlertDialog.Builder(this).setMessage("Erase all of Amma's progress?")
                .setPositiveButton("Erase") { _, _ -> Store.reset(); recreate() }
                .setNegativeButton("Cancel", null).show()
        })
        root.addView(label("9. Last task steps (send a screenshot of this if a task goes wrong)", 20f, C.ink, bold = true))
        root.addView(card(Store.taskLog.ifEmpty { "No tasks yet." }, size = 13f))
        root.addView(label("Privacy: the helper reads the screen only when Amma presses the button. In WhatsApp/SMS it sends only button names, never messages. It never works in payment/bank apps.", 14f, C.grey))
        scrollPage(root)
    }

    private fun appInfo() {
        startActivity(Intent(Settings.ACTION_APPLICATION_DETAILS_SETTINGS, Uri.parse("package:$packageName")))
    }
}
