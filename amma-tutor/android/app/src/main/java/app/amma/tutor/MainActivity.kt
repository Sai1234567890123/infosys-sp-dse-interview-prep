package app.amma.tutor

import android.Manifest
import android.app.Activity
import android.content.Intent
import android.content.pm.PackageManager
import android.graphics.Color
import android.os.Build
import android.os.Bundle
import android.widget.Button
import android.widget.LinearLayout
import android.widget.TextView

/** Home screen: talk, today's lesson, all lessons, English practice. Settings for her son are at the bottom. */
class MainActivity : Activity() {
    private lateinit var ear: Ear
    private val cloudEar = CloudEar()
    private lateinit var stats: TextView
    private lateinit var warn: TextView
    private lateinit var chat: LinearLayout
    private lateinit var talkBtn: Button
    private lateinit var engBtn: Button
    private var greeted = false

    override fun onCreate(s: Bundle?) {
        super.onCreate(s)
        Store.init(this); Lessons.load(this); Speaker.init(this)
        ear = Ear(this)
        ReminderReceiver.schedule(this)
        val root = column()
        root.addView(label("నమస్కారం అమ్మా 🙏", 32f, C.orange, bold = true))
        stats = label("", 20f, C.grey); root.addView(stats)
        warn = card("", Color.parseColor("#FFCDD2"), 18f); root.addView(warn)
        talkBtn = bigButton("🎤 మాట్లాడండి", C.orange, 30f) { talk("telugu") }
        root.addView(talkBtn)
        root.addView(bigButton("📖 ఈరోజు పాఠం", C.green, 26f) { startActivity(Intent(this, LessonActivity::class.java)) })
        root.addView(bigButton("📚 అన్ని పాఠాలు", C.blue, 24f) { startActivity(Intent(this, LessonsActivity::class.java)) })
        root.addView(bigButton("📷 చూపించి అడగండి", C.blue, 24f) { startActivity(Intent(this, VisionActivity::class.java)) })
        engBtn = bigButton("🇬🇧 ఇంగ్లీష్ మాట్లాడదాం", C.purple, 24f) { talk("english") }
        root.addView(engBtn)
        chat = LinearLayout(this).apply { orientation = LinearLayout.VERTICAL }
        root.addView(chat)
        root.addView(bigButton("⚙ అబ్బాయి కోసం (Settings for son)", C.grey, 16f) { startActivity(Intent(this, SettingsActivity::class.java)) })
        scrollPage(root)
        askPermissions()
    }

    override fun onResume() {
        super.onResume()
        val next = Lessons.next()?.title ?: "అన్నీ పూర్తి ✅"
        stats.text = "⭐ ${Store.xp} పాయింట్లు   🔥 ${Store.streak} రోజులు\nతర్వాతి పాఠం: $next"
        val problems = mutableListOf<String>()
        if (!helperOn(this)) problems.add("అమ్మ బటన్ (సహాయం) ఆన్ కాలేదు — Turn on helper in Settings")
        if (Store.serverUrl.isEmpty()) problems.add("ఇంటర్నెట్ AI సెట్ కాలేదు — Set server in Settings")
        warn.text = problems.joinToString("\n")
        warn.visibility = if (problems.isEmpty()) android.view.View.GONE else android.view.View.VISIBLE
        if (!greeted) {
            greeted = true
            Speaker.say("నమస్కారం అమ్మా. మాట్లాడాలంటే పెద్ద ఆరెంజ్ బటన్ నొక్కండి. పాఠం కోసం ఆకుపచ్చ బటన్ నొక్కండి.")
        }
    }

    private fun askPermissions() {
        val want = mutableListOf<String>()
        if (checkSelfPermission(Manifest.permission.RECORD_AUDIO) != PackageManager.PERMISSION_GRANTED) want.add(Manifest.permission.RECORD_AUDIO)
        if (Store.family.isNotEmpty() && checkSelfPermission(Manifest.permission.CALL_PHONE) != PackageManager.PERMISSION_GRANTED) want.add(Manifest.permission.CALL_PHONE)
        if (Build.VERSION.SDK_INT >= 33 && checkSelfPermission(Manifest.permission.POST_NOTIFICATIONS) != PackageManager.PERMISSION_GRANTED)
            want.add(Manifest.permission.POST_NOTIFICATIONS)
        if (want.isNotEmpty()) requestPermissions(want.toTypedArray(), 1)
    }

    private fun bubble(text: String, mine: Boolean) {
        chat.addView(card(text, if (mine) Color.parseColor("#F3E5F5") else Color.parseColor("#E8F5E9"), 22f), 0)
        while (chat.childCount > 6) chat.removeViewAt(chat.childCount - 1)
    }

    private fun talk(mode: String) {
        if (checkSelfPermission(Manifest.permission.RECORD_AUDIO) != PackageManager.PERMISSION_GRANTED) { askPermissions(); return }
        val btn = if (mode == "english") engBtn else talkBtn
        val idle = btn.text
        if (ear.busy) { ear.cancel(); btn.text = idle; return }
        if (cloudEar.busy) { cloudEar.cancel(); btn.text = idle; return }
        btn.text = "👂 వింటున్నా..."
        if (mode == "telugu" && CloudVoice.on) {
            cloudEar.record(onState = { st -> if (st == "thinking") btn.text = "🤔 ఆలోచిస్తున్నా..." }) { wav ->
                btn.text = idle
                if (wav == null) { Speaker.say(earError(android.speech.SpeechRecognizer.ERROR_NO_MATCH)); return@record }
                Assistant.handle(this, "", mode, emptyList(), "Amma app", audio = wav) { r ->
                    if (r.heard.isNotBlank()) bubble("🙋 ${r.heard}", true)
                    bubble(r.say, false)
                    Speaker.say(r.say)
                    val svc = AmmaAccessibilityService.instance
                    if (r.cont && svc != null) svc.runTask(r.heard.ifBlank { r.say }, r) else Assistant.perform(this, r)
                }
            }
            return
        }
        val lang = if (mode == "english") "en-IN" else "te-IN"
        ear.listen(lang, onState = { st -> if (st == "thinking") btn.text = "🤔 ఆలోచిస్తున్నా..." }) { text, code ->
            btn.text = idle
            if (text.isNullOrBlank()) { Speaker.say(earError(code)); return@listen }
            bubble("🙋 $text", true)
            Assistant.handle(this, text, mode, emptyList(), "Amma app") { r ->
                bubble(r.say, false)
                Speaker.say(r.say)
                val svc = AmmaAccessibilityService.instance
                if (r.cont && svc != null) svc.runTask(text, r) else Assistant.perform(this, r)
            }
        }
    }
}
