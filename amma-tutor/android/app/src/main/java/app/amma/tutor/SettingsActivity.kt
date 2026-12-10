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

        root.addView(label("5. Progress", 20f, C.ink, bold = true))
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
        root.addView(label("6. Last task steps (send a screenshot of this if a task goes wrong)", 20f, C.ink, bold = true))
        root.addView(card(Store.taskLog.ifEmpty { "No tasks yet." }, size = 13f))
        root.addView(label("Privacy: the helper reads the screen only when Amma presses the button. In WhatsApp/SMS it sends only button names, never messages. It never works in payment/bank apps.", 14f, C.grey))
        scrollPage(root)
    }

    private fun appInfo() {
        startActivity(Intent(Settings.ACTION_APPLICATION_DETAILS_SETTINGS, Uri.parse("package:$packageName")))
    }
}
