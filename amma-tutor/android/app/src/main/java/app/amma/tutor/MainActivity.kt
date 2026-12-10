package app.amma.tutor

import android.Manifest
import android.animation.ObjectAnimator
import android.animation.ValueAnimator
import android.app.Activity
import android.content.Intent
import android.content.pm.PackageManager
import android.graphics.Color
import android.graphics.Typeface
import android.graphics.drawable.GradientDrawable
import android.os.Build
import android.os.Bundle
import android.text.InputType
import android.view.Gravity
import android.view.HapticFeedbackConstants
import android.view.View
import android.view.ViewGroup
import android.view.inputmethod.EditorInfo
import android.view.inputmethod.InputMethodManager
import android.widget.EditText
import android.widget.FrameLayout
import android.widget.HorizontalScrollView
import android.widget.LinearLayout
import android.widget.ProgressBar
import android.widget.TextView
import java.text.SimpleDateFormat
import java.util.Calendar
import java.util.Date
import java.util.Locale

/**
 * Home screen. One big round mic in the middle (tap and speak), a status line that always says
 * what the helper is doing, a replay button, a box to type in, example questions to tap,
 * big tiles for the things she does most, and the conversation below.
 */
class MainActivity : Activity() {
    private lateinit var ear: Ear
    private val cloudEar = CloudEar()
    private lateinit var greet: TextView
    private lateinit var stats: TextView
    private lateinit var bar: ProgressBar
    private lateinit var nextLesson: TextView
    private lateinit var warn: TextView
    private lateinit var chat: LinearLayout
    private lateinit var mic: TextView
    private lateinit var halo: View
    private lateinit var status: TextView
    private lateinit var replay: TextView
    private lateinit var input: EditText
    private var pulse: ObjectAnimator? = null
    private var listeningMode = ""
    private var greeted = false

    override fun onCreate(s: Bundle?) {
        super.onCreate(s)
        Store.init(this); Lessons.load(this); Speaker.init(this)
        ear = Ear(this)
        ReminderReceiver.schedule(this)
        Assistant.warmUp()

        val root = column().apply { isFocusableInTouchMode = true; requestFocus() }   // keyboard stays closed until she taps the box
        greet = label("", 30f, C.orange, bold = true).apply { gravity = Gravity.CENTER }
        root.addView(greet)
        root.addView(label(SimpleDateFormat("EEEE, d MMMM", Locale("te", "IN")).format(Date()), 18f, C.grey).apply { gravity = Gravity.CENTER })
        warn = card("", Color.parseColor("#FFCDD2"), 18f).apply { setOnClickListener { open(SettingsActivity::class.java) } }
        root.addView(warn)
        root.addView(progressCard())
        root.addView(micBlock())
        root.addView(typeRow())
        // newest answer right under the mic, so she never has to scroll to see it
        chat = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL; setPadding(0, dp(6), 0, 0)
            layoutParams = LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT)
        }
        root.addView(chat)
        root.addView(chips())
        root.addView(section("ఒక్క నొక్కుతో"))
        root.addView(tiles())
        root.addView(label("⚙ అబ్బాయి కోసం (Settings for son)", 16f, C.grey).apply {
            gravity = Gravity.CENTER; setPadding(dp(8), dp(24), dp(8), dp(8))
            setOnClickListener { open(SettingsActivity::class.java) }
        })
        scrollPage(root)
        askPermissions()
    }

    override fun onResume() {
        super.onResume()
        greet.text = greeting()
        val done = Store.done().size; val total = Lessons.all.size.coerceAtLeast(1)
        stats.text = "⭐ ${Store.xp}    🔥 ${Store.streak} రోజులు    ✅ $done/$total పాఠాలు"
        bar.max = total; bar.progress = done
        nextLesson.text = "▶ తర్వాతి పాఠం: " + (Lessons.next()?.title ?: "అన్నీ పూర్తి ✅")
        val problems = mutableListOf<String>()
        if (!helperOn(this)) problems.add("⚠ అమ్మ బటన్ (సహాయం) ఆన్ కాలేదు — Turn on helper in Settings")
        if (Store.serverUrl.isEmpty()) problems.add("⚠ ఇంటర్నెట్ AI సెట్ కాలేదు — Set server in Settings")
        warn.text = problems.joinToString("\n")
        warn.visibility = if (problems.isEmpty()) View.GONE else View.VISIBLE
        replay.visibility = if (Assistant.lastSay.isEmpty()) View.GONE else View.VISIBLE
        if (!greeted) {
            greeted = true
            Speaker.say("${greeting()}. మాట్లాడాలంటే మధ్యలో ఉన్న పెద్ద ఆరెంజ్ బటన్ నొక్కండి.")
        }
    }

    override fun onPause() { super.onPause(); if (ear.busy) ear.cancel(); if (cloudEar.busy) cloudEar.cancel(); setIdle() }

    private fun greeting(): String = when (Calendar.getInstance().get(Calendar.HOUR_OF_DAY)) {
        in 4..11 -> "శుభోదయం అమ్మా 🌅"
        in 12..16 -> "నమస్కారం అమ్మా 🙏"
        in 17..20 -> "శుభ సాయంత్రం అమ్మా 🌇"
        else -> "నమస్కారం అమ్మా 🌙"
    }

    // ---------- building blocks ----------

    private fun open(c: Class<*>) = startActivity(Intent(this, c))

    private fun section(t: String) = label(t, 20f, C.ink, bold = true).apply { setPadding(dp(4), dp(18), dp(4), dp(4)) }

    private fun progressCard(): View {
        val box = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL; background = rounded(Color.WHITE, 18)
            setPadding(dp(16), dp(12), dp(16), dp(12)); elevation = dp(2).toFloat()
            layoutParams = LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT).apply { topMargin = dp(8) }
            setOnClickListener { it.haptic(); open(LessonActivity::class.java) }
        }
        stats = label("", 18f, C.ink, bold = true); box.addView(stats)
        bar = ProgressBar(this, null, android.R.attr.progressBarStyleHorizontal).apply {
            progressTintList = android.content.res.ColorStateList.valueOf(C.green)
            layoutParams = LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, dp(14)).apply { topMargin = dp(6); bottomMargin = dp(6) }
        }
        box.addView(bar)
        nextLesson = label("", 18f, C.green, bold = true); box.addView(nextLesson)
        return box
    }

    private fun micBlock(): View {
        val col = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL; gravity = Gravity.CENTER_HORIZONTAL
            setPadding(0, dp(18), 0, dp(4))
        }
        val size = dp(170)
        val frame = FrameLayout(this).apply { layoutParams = LinearLayout.LayoutParams(dp(210), dp(210)) }
        halo = View(this).apply {
            background = GradientDrawable().apply { shape = GradientDrawable.OVAL; setColor(Color.parseColor("#33E65100")) }
            layoutParams = FrameLayout.LayoutParams(dp(210), dp(210), Gravity.CENTER); alpha = 0f
        }
        mic = TextView(this).apply {
            text = "🎤\nమాట్లాడండి"; textSize = 24f; setTextColor(Color.WHITE); gravity = Gravity.CENTER
            typeface = Typeface.DEFAULT_BOLD; elevation = dp(8).toFloat()
            background = GradientDrawable().apply { shape = GradientDrawable.OVAL; setColor(C.orange); setStroke(dp(4), Color.WHITE) }
            layoutParams = FrameLayout.LayoutParams(size, size, Gravity.CENTER)
            contentDescription = "మాట్లాడండి"
            setOnClickListener { it.haptic(); talk("telugu") }
        }
        frame.addView(halo); frame.addView(mic)
        col.addView(frame)
        status = label("పెద్ద బటన్ నొక్కి తెలుగులో అడగండి", 19f, C.grey).apply { gravity = Gravity.CENTER }
        col.addView(status)
        replay = label("🔊 మళ్ళీ వినండి", 20f, C.blue, bold = true).apply {
            gravity = Gravity.CENTER; background = rounded(Color.parseColor("#E3F2FD"), 24)
            setPadding(dp(20), dp(10), dp(20), dp(10))
            layoutParams = LinearLayout.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT, ViewGroup.LayoutParams.WRAP_CONTENT).apply { topMargin = dp(6) }
            setOnClickListener { it.haptic(); Speaker.stop(); speak(Assistant.lastSay) }
        }
        col.addView(replay)
        return col
    }

    private fun typeRow(): View {
        val row = LinearLayout(this).apply {
            orientation = LinearLayout.HORIZONTAL; gravity = Gravity.CENTER_VERTICAL
            background = rounded(Color.WHITE, 28); setPadding(dp(14), dp(4), dp(6), dp(4))
            layoutParams = LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT).apply { topMargin = dp(14) }
        }
        input = EditText(this).apply {
            hint = "✍ ఇక్కడ టైప్ చేసి అడగండి"; textSize = 20f; background = null
            inputType = InputType.TYPE_CLASS_TEXT; imeOptions = EditorInfo.IME_ACTION_SEND
            contentDescription = "type-box"
            layoutParams = LinearLayout.LayoutParams(0, ViewGroup.LayoutParams.WRAP_CONTENT, 1f)
            setOnEditorActionListener { _, id, _ -> if (id == EditorInfo.IME_ACTION_SEND) { sendTyped(); true } else false }
        }
        val send = TextView(this).apply {
            text = "➤"; textSize = 26f; setTextColor(Color.WHITE); gravity = Gravity.CENTER
            background = GradientDrawable().apply { shape = GradientDrawable.OVAL; setColor(C.green) }
            layoutParams = LinearLayout.LayoutParams(dp(52), dp(52)); contentDescription = "send-box"
            setOnClickListener { it.haptic(); sendTyped() }
        }
        row.addView(input); row.addView(send)
        return row
    }

    private fun sendTyped() {
        val t = input.text.toString().trim()
        if (t.isEmpty()) { Speaker.say("అమ్మా, ముందు పెట్టెలో టైప్ చేయండి."); return }
        val imm = getSystemService(INPUT_METHOD_SERVICE) as InputMethodManager
        input.clearComposingText(); input.text.clear(); imm.restartInput(input)
        imm.hideSoftInputFromWindow(input.windowToken, 0)
        Store.addXp(2)   // a little reward for typing practice
        ask(t)
    }

    private val examples = listOf(
        "వాట్సాప్‌లో ఫోటో ఎలా పంపాలి?",
        "రేపు ఉదయం 8 గంటలకి మందులు గుర్తు చెయ్యి",
        "ఇప్పుడు టైం ఎంత?",
        "ఇంగ్లీష్‌లో Good morning అంటే ఏంటి?",
        "నేను ఎంత నేర్చుకున్నాను?"
    )

    private fun chips(): View {
        val row = LinearLayout(this).apply { orientation = LinearLayout.HORIZONTAL; setPadding(0, dp(10), 0, 0) }
        for (e in examples) row.addView(label("💡 $e", 17f, C.purple).apply {
            background = rounded(Color.parseColor("#F3E5F5"), 20); setPadding(dp(14), dp(10), dp(14), dp(10))
            layoutParams = LinearLayout.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT, ViewGroup.LayoutParams.WRAP_CONTENT).apply { rightMargin = dp(8) }
            setOnClickListener { it.haptic(); ask(e) }
        })
        return HorizontalScrollView(this).apply { isHorizontalScrollBarEnabled = false; addView(row) }
    }

    private fun tiles(): View {
        val fam = Store.family.firstOrNull()
        val items = listOf(
            Triple("💬", "వాట్సాప్", Color.parseColor("#2E7D32")) to { if (!Apps.open(this, "whatsapp")) Speaker.say("అమ్మా, వాట్సాప్ దొరకలేదు.") },
            Triple("▶", "యూట్యూబ్", Color.parseColor("#C62828")) to { if (!Apps.open(this, "youtube")) Speaker.say("అమ్మా, యూట్యూబ్ దొరకలేదు.") },
            Triple("📞", if (fam != null) "${fam.first}కి ఫోన్" else "ఫోన్", Color.parseColor("#1565C0")) to {
                if (fam != null) { Family.dial(this, fam.first); Speaker.say("అమ్మా, ఆకుపచ్చ బటన్ నొక్కండి.") } else Apps.open(this, "phone")
            },
            Triple("📷", "చూపించి అడగండి", Color.parseColor("#00838F")) to { open(VisionActivity::class.java) },
            Triple("📖", "ఈరోజు పాఠం", Color.parseColor("#EF6C00")) to { open(LessonActivity::class.java) },
            Triple("📚", "అన్ని పాఠాలు", Color.parseColor("#5D4037")) to { open(LessonsActivity::class.java) },
            Triple("🇬🇧", "ఇంగ్లీష్ మాట్లాడదాం", C.purple) to { talk("english") },
            Triple("⏰", "నా గుర్తులు", Color.parseColor("#455A64")) to { sayReminders() }
        )
        val grid = LinearLayout(this).apply { orientation = LinearLayout.VERTICAL }
        items.chunked(2).forEach { pair ->
            val row = LinearLayout(this).apply { orientation = LinearLayout.HORIZONTAL }
            pair.forEach { (t, act) ->
                row.addView(LinearLayout(this).apply {
                    orientation = LinearLayout.VERTICAL; gravity = Gravity.CENTER
                    background = rounded(t.third, 20); elevation = dp(3).toFloat()
                    setPadding(dp(8), dp(14), dp(8), dp(14))
                    layoutParams = LinearLayout.LayoutParams(0, dp(118), 1f).apply { setMargins(dp(5), dp(5), dp(5), dp(5)) }
                    addView(label(t.first, 34f, Color.WHITE).apply { gravity = Gravity.CENTER })
                    addView(label(t.second, 18f, Color.WHITE, bold = true).apply { gravity = Gravity.CENTER; maxLines = 2 })
                    contentDescription = t.second
                    setOnClickListener { it.haptic(); act() }
                })
            }
            grid.addView(row)
        }
        return grid
    }

    private fun sayReminders() {
        val list = Reminders.all()
        if (list.isEmpty()) { speak("అమ్మా, ఇంకా గుర్తులు ఏమీ లేవు. పెద్ద బటన్ నొక్కి, రాత్రి 8 గంటలకి మందులు గుర్తు చెయ్యి అని చెప్పండి."); return }
        speak("అమ్మా, మీ గుర్తులు: " + list.joinToString(". ") { "${if (it.hour % 12 == 0) 12 else it.hour % 12}:${"%02d".format(it.minute)} ${if (it.hour < 12) "ఉదయం" else if (it.hour < 17) "మధ్యాహ్నం" else "సాయంత్రం/రాత్రి"} కి ${it.text}" + if (it.daily) ", రోజూ" else "" })
    }

    private fun View.haptic() { performHapticFeedback(HapticFeedbackConstants.VIRTUAL_KEY) }

    // ---------- status, mic animation, conversation ----------

    private fun setStatus(t: String) { status.text = t }

    private fun setListening(on: Boolean) {
        pulse?.cancel(); pulse = null
        if (on) {
            mic.text = "👂\nవింటున్నా"
            (mic.background as GradientDrawable).setColor(C.green)
            halo.alpha = 1f
            pulse = ObjectAnimator.ofPropertyValuesHolder(halo,
                android.animation.PropertyValuesHolder.ofFloat("scaleX", 0.8f, 1.05f),
                android.animation.PropertyValuesHolder.ofFloat("scaleY", 0.8f, 1.05f)).apply {
                duration = 700; repeatCount = ValueAnimator.INFINITE; repeatMode = ValueAnimator.REVERSE; start()
            }
        } else {
            halo.alpha = 0f; halo.scaleX = 1f; halo.scaleY = 1f
        }
    }

    private fun setThinking() {
        setListening(false)
        mic.text = "🤔\nఆలోచిస్తున్నా"
        (mic.background as GradientDrawable).setColor(C.blue)
        setStatus("🤔 ఒక్క నిమిషం అమ్మా...")
    }

    private fun setIdle() {
        if (!::mic.isInitialized) return
        setListening(false)
        listeningMode = ""
        mic.text = "🎤\nమాట్లాడండి"
        (mic.background as GradientDrawable).setColor(C.orange)
    }

    private fun speak(text: String) {
        if (text.isBlank()) return
        setStatus("🔊 చెప్తున్నా... (ఆపాలంటే పెద్ద బటన్ నొక్కండి)")
        replay.visibility = View.VISIBLE
        Speaker.say(text) { setStatus("పెద్ద బటన్ నొక్కి తెలుగులో అడగండి") }
    }

    private fun bubble(text: String, mine: Boolean) {
        val b = label(text, 21f, C.ink).apply {
            background = rounded(if (mine) Color.parseColor("#EDE7F6") else Color.WHITE, 18)
            setPadding(dp(14), dp(12), dp(14), dp(12)); elevation = dp(1).toFloat()
            layoutParams = LinearLayout.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT, ViewGroup.LayoutParams.WRAP_CONTENT).apply {
                topMargin = dp(6); gravity = if (mine) Gravity.END else Gravity.START
                if (mine) leftMargin = dp(48) else rightMargin = dp(48)
            }
            if (!mine) { this.text = "🔊 $text"; setOnClickListener { it.haptic(); Speaker.stop(); speak(text) } }
        }
        chat.addView(b, 0)
        while (chat.childCount > 4) chat.removeViewAt(chat.childCount - 1)
    }

    /** A question she typed or an example she tapped: same path as speaking it. */
    private fun ask(text: String) {
        Speaker.stop()
        bubble("🙋 $text", true)
        setThinking()
        Assistant.handle(this, text, "telugu", emptyList(), "Amma app") { r -> onReply(r, text) }
    }

    private fun onReply(r: Reply, said: String) {
        setIdle()
        if (r.heard.isNotBlank() && said.isEmpty()) bubble("🙋 ${r.heard}", true)
        bubble(r.say, false)
        speak(r.say)
        val svc = AmmaAccessibilityService.instance
        if (r.cont && svc != null) svc.runTask(said.ifBlank { r.heard.ifBlank { r.say } }, r) else Assistant.perform(this, r)
    }

    private fun askPermissions() {
        val want = mutableListOf<String>()
        if (checkSelfPermission(Manifest.permission.RECORD_AUDIO) != PackageManager.PERMISSION_GRANTED) want.add(Manifest.permission.RECORD_AUDIO)
        if (Store.family.isNotEmpty() && checkSelfPermission(Manifest.permission.CALL_PHONE) != PackageManager.PERMISSION_GRANTED) want.add(Manifest.permission.CALL_PHONE)
        if (Build.VERSION.SDK_INT >= 33 && checkSelfPermission(Manifest.permission.POST_NOTIFICATIONS) != PackageManager.PERMISSION_GRANTED)
            want.add(Manifest.permission.POST_NOTIFICATIONS)
        if (want.isNotEmpty()) requestPermissions(want.toTypedArray(), 1)
    }

    private fun talk(mode: String) {
        if (checkSelfPermission(Manifest.permission.RECORD_AUDIO) != PackageManager.PERMISSION_GRANTED) { askPermissions(); return }
        // tap again while listening or speaking = stop
        if (ear.busy) { ear.cancel(); setIdle(); setStatus("సరే అమ్మా, ఆపాను."); return }
        if (cloudEar.busy) { cloudEar.cancel(); setIdle(); setStatus("సరే అమ్మా, ఆపాను."); return }
        Speaker.stop()
        Assistant.warmUp()
        listeningMode = mode
        setListening(true)
        setStatus(if (mode == "english") "👂 Speak in English, అమ్మా..." else "👂 వింటున్నా... చెప్పండి అమ్మా")
        if (mode == "telugu" && CloudVoice.on) {
            cloudEar.record(onState = { st -> if (st == "thinking") setThinking() }) { wav ->
                if (wav == null) { setIdle(); speak(earError(android.speech.SpeechRecognizer.ERROR_NO_MATCH)); return@record }
                setThinking()
                Assistant.handle(this, "", mode, emptyList(), "Amma app", audio = wav) { r -> onReply(r, "") }
            }
            return
        }
        val lang = if (mode == "english") "en-IN" else "te-IN"
        ear.listen(lang, onState = { st -> if (st == "thinking") setThinking() }) { text, code ->
            if (text.isNullOrBlank()) { setIdle(); speak(earError(code)); return@listen }
            bubble("🙋 $text", true)
            setThinking()
            Assistant.handle(this, text, mode, emptyList(), "Amma app") { r -> onReply(r, text) }
        }
    }
}
