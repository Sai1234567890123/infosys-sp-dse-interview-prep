package app.amma.tutor

import android.Manifest
import android.app.Activity
import android.content.Intent
import android.content.pm.PackageManager
import android.graphics.Color
import android.os.Bundle
import android.text.InputType
import android.view.Gravity
import android.view.ViewGroup
import android.widget.Button
import android.widget.EditText
import android.widget.LinearLayout
import android.widget.ProgressBar
import android.widget.TextView

/** One lesson, step by step, with voice. Like a Duolingo lesson, but spoken in Telugu. */
class LessonActivity : Activity() {
    companion object { @Volatile var doneFlag = false }

    private lateinit var lesson: Lesson
    private var idx = 0
    private var tries = 0
    private var order: List<Int> = emptyList()   // quiz options in shuffled order
    private lateinit var body: LinearLayout
    private lateinit var counter: TextView
    private lateinit var bar: ProgressBar
    private lateinit var next: Button
    private lateinit var ear: Ear
    private val praises = listOf("చాలా బాగా చేశారు అమ్మా!", "శభాష్ అమ్మా!", "అద్భుతం అమ్మా!", "బాగుంది అమ్మా, మీరు నేర్చేసుకుంటున్నారు!")

    override fun onCreate(s: Bundle?) {
        super.onCreate(s)
        Store.init(this); Lessons.load(this); Speaker.init(this)
        ear = Ear(this)
        val l = Lessons.byId(intent.getStringExtra("id")) ?: Lessons.byId(Store.currentLesson) ?: Lessons.next()
        if (l == null) { allDone(); return }
        lesson = l
        Store.currentLesson = l.id
        build()
        show(0)
    }

    override fun onResume() {
        super.onResume()
        if (doneFlag && ::lesson.isInitialized) {
            doneFlag = false
            Speaker.say(praises.random()) { show(idx + 1) }
        }
    }

    override fun onDestroy() { AmmaAccessibilityService.watcher = null; super.onDestroy() }

    private fun build() {
        val root = column()
        root.addView(label(lesson.unit, 18f, C.grey))
        root.addView(label(lesson.title, 28f, C.orange, bold = true))
        counter = label("", 18f, C.grey)
        root.addView(counter)
        bar = ProgressBar(this, null, android.R.attr.progressBarStyleHorizontal).apply {
            max = lesson.steps.size
            layoutParams = LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, dp(14))
        }
        root.addView(bar)
        body = LinearLayout(this).apply { orientation = LinearLayout.VERTICAL }
        root.addView(body)
        root.addView(bigButton("🔊 మళ్ళీ వినండి", C.blue, 20f) { speakStep() })
        root.addView(bigButton("🙋 ప్రశ్న అడగండి", C.purple, 20f) { ask() })
        next = bigButton("తర్వాత ▶", C.green) { show(idx + 1) }
        root.addView(next)
        scrollPage(root)
    }

    private fun step() = lesson.steps[idx]

    private fun canGoOn(ok: Boolean) { next.isEnabled = ok; next.alpha = if (ok) 1f else 0.35f }

    private fun show(i: Int) {
        AmmaAccessibilityService.watcher = null
        Speaker.stop()
        if (i >= lesson.steps.size) { finishLesson(); return }
        idx = i; tries = 0
        order = lesson.steps[i].opts.indices.shuffled()
        counter.text = "${i + 1} / ${lesson.steps.size}"
        bar.progress = i
        body.removeAllViews()
        val st = step()
        when (st.t) {
            "tap" -> tapStep(st)
            "do" -> doStep(st)
            "quiz" -> quizStep(st)
            "repeat" -> repeatStep(st)
            "type" -> typeStep(st)
            else -> { body.addView(card(st.te)); canGoOn(true) }
        }
        speakStep()
    }

    private fun speakStep() {
        val st = step()
        Speaker.stop()
        when (st.t) {
            "quiz" -> {
                Speaker.say(st.te)
                order.forEachIndexed { n, k -> Speaker.say("${n + 1}. ${st.opts[k]}") }
            }
            "repeat" -> {
                Speaker.say(st.te.ifEmpty { "ఈ ఇంగ్లీష్ మాట వినండి." })
                Speaker.say(st.en, "en")
                Speaker.say("అంటే, ${st.mean}. ఇప్పుడు మైక్ బటన్ నొక్కి మీరు చెప్పండి.")
            }
            else -> Speaker.say(st.te)
        }
    }

    private fun good(then: () -> Unit) { canGoOn(true); Speaker.stop(); Speaker.say(praises.random()) { then() } }

    private fun tapStep(st: Step) {
        body.addView(card(st.te))
        val need = if (st.long) 1 else 3
        var count = 0
        val target = Button(this).apply {
            text = if (st.long) "👆\nఇక్కడ నొక్కి పట్టుకోండి" else "👆\nఇక్కడ నొక్కండి"
            textSize = 24f; setTextColor(Color.WHITE); isAllCaps = false
            background = android.graphics.drawable.GradientDrawable().apply { shape = android.graphics.drawable.GradientDrawable.OVAL; setColor(C.orange) }
            layoutParams = LinearLayout.LayoutParams(dp(220), dp(220)).apply { gravity = Gravity.CENTER_HORIZONTAL; topMargin = dp(12) }
        }
        val status = label("", 22f, C.green, bold = true).apply { gravity = Gravity.CENTER }
        fun hit() {
            count++
            status.text = "✅ ".repeat(count)
            if (count >= need) good { show(idx + 1) } else Speaker.say("బాగుంది! ఇంకోసారి.")
        }
        if (st.long) {
            target.setOnClickListener { Speaker.say("అమ్మా, వెంటనే వదలకండి. వేలు అలాగే రెండు సెకన్లు ఉంచండి.") }
            target.setOnLongClickListener { hit(); true }
        } else target.setOnClickListener { hit() }
        body.addView(target); body.addView(status)
        canGoOn(false)
    }

    private fun doStep(st: Step) {
        body.addView(card(st.te))
        if (st.hint.isNotEmpty()) body.addView(label("💡 " + st.hint, 20f, C.grey))
        canGoOn(false)
        if (!helperOn(this)) {
            body.addView(card("సహాయం బటన్ ఆన్ కాలేదు. అబ్బాయి సెట్టింగ్స్‌లో ఆన్ చేయాలి.\n(Helper is off: turn it on in Settings.)", Color.parseColor("#FFCDD2"), 18f))
            canGoOn(true); return
        }
        body.addView(bigButton("సరే, చేస్తాను 👍", C.orange) {
            Speaker.say("సరే అమ్మా, ఇప్పుడు చేయండి. అయిపోగానే నేను మళ్ళీ ఇక్కడికి తెస్తాను.")
            AmmaAccessibilityService.watcher = { pkg ->
                val home = AmmaAccessibilityService.homePkg
                val ok = (st.home && (pkg == home || pkg.contains("launcher"))) || st.pkgs.any { pkg.startsWith(it) }
                if (ok) {
                    AmmaAccessibilityService.watcher = null
                    doneFlag = true
                    Store.addXp(2)
                    mainHandler.postDelayed({ AmmaAccessibilityService.instance?.bringLessonBack() }, 2500)
                }
            }
        })
        body.addView(bigButton("వదిలేయండి (skip)", C.grey, 18f) { show(idx + 1) })
    }

    private fun quizStep(st: Step) {
        body.addView(card("❓ " + st.te))
        var first = true
        canGoOn(false)
        order.forEachIndexed { n, k ->
            lateinit var b: Button
            b = bigButton("${n + 1}. ${st.opts[k]}", C.blue, 22f) {
                if (k == st.ans) {
                    b.background = rounded(C.green)
                    if (first) Store.addXp(2)
                    good { show(idx + 1) }
                } else {
                    first = false
                    b.background = rounded(C.red)
                    Speaker.stop()
                    Speaker.say("కాదు అమ్మా. " + st.why.ifEmpty { "మళ్ళీ ఆలోచించి చూడండి." })
                }
            }
            body.addView(b)
        }
    }

    private fun repeatStep(st: Step) {
        if (st.te.isNotEmpty()) body.addView(label(st.te, 20f, C.grey))
        body.addView(card(st.en, Color.parseColor("#E3F2FD"), 32f).apply { gravity = Gravity.CENTER })
        body.addView(label("పలకడం: ${st.read}", 24f, C.ink, bold = true).apply { gravity = Gravity.CENTER })
        body.addView(label("అర్థం: ${st.mean}", 22f, C.grey).apply { gravity = Gravity.CENTER })
        val heard = label("", 22f, C.ink).apply { gravity = Gravity.CENTER }
        canGoOn(false)
        lateinit var mic: Button
        mic = bigButton("🎤 నేను చెబుతాను", C.orange) {
            if (!micOk()) return@bigButton
            mic.text = "🎤 వింటున్నా..."
            ear.listen("en-IN", onState = {}) { text, code ->
                mic.text = "🎤 నేను చెబుతాను"
                if (text.isNullOrBlank()) { Speaker.say(earError(code)); return@listen }
                val sc = similarity(text, st.en)
                heard.text = "మీరు అన్నది: $text  (${(sc * 100).toInt()}%)"
                if (sc >= 0.6) { Store.addXp(2); good { show(idx + 1) } }
                else {
                    tries++
                    Speaker.say("దగ్గరగా వచ్చారు అమ్మా. మళ్ళీ వినండి.")
                    Speaker.say(st.en, "en")
                    if (tries >= 3) { canGoOn(true); Speaker.say("పర్వాలేదు అమ్మా, తర్వాత మళ్ళీ ప్రాక్టీస్ చేద్దాం.") }
                }
            }
        }
        body.addView(mic); body.addView(heard)
    }

    private fun typeStep(st: Step) {
        body.addView(card(st.te))
        body.addView(label(st.target, 34f, C.orange, bold = true).apply { gravity = Gravity.CENTER })
        val box = EditText(this).apply {
            textSize = 28f; inputType = InputType.TYPE_CLASS_TEXT or InputType.TYPE_TEXT_FLAG_NO_SUGGESTIONS
            background = rounded(Color.WHITE, 12); setPadding(dp(16), dp(16), dp(16), dp(16))
            hint = "ఇక్కడ నొక్కి టైప్ చేయండి"
        }
        body.addView(box)
        canGoOn(false)
        fun norm(s: String) = s.trim().lowercase().replace(Regex("[\\s.,!?]+"), " ").trim()
        body.addView(bigButton("చూడండి ✔", C.green) {
            if (norm(box.text.toString()) == norm(st.target)) { Store.addXp(2); good { show(idx + 1) } }
            else {
                tries++
                Speaker.say("ఇంకా కొంచెం అమ్మా. పైన పెద్ద అక్షరాలు చూసి అలాగే టైప్ చేయండి.")
                if (tries >= 3) canGoOn(true)
            }
        })
    }

    private fun ask() {
        if (!micOk()) return
        Speaker.say("అడగండి అమ్మా.") {
            ear.listen("te-IN", onState = {}) { text, code ->
                if (text.isNullOrBlank()) { Speaker.say(earError(code)); return@listen }
                body.addView(card("🙋 $text", Color.parseColor("#F3E5F5"), 20f))
                Assistant.handle(this, text, "lesson", listOf("Lesson: ${lesson.title}", step().te, step().en).filter { it.isNotBlank() }, "Amma lesson") { r ->
                    body.addView(card(r.say, Color.parseColor("#E8F5E9"), 20f))
                    Speaker.say(r.say)
                    if (r.action != "highlight" && r.action != "tap") Assistant.perform(this, r)
                }
            }
        }
    }

    private fun micOk(): Boolean {
        if (checkSelfPermission(Manifest.permission.RECORD_AUDIO) == PackageManager.PERMISSION_GRANTED) return true
        requestPermissions(arrayOf(Manifest.permission.RECORD_AUDIO), 1)
        return false
    }

    private fun finishLesson() {
        Store.markDone(lesson.id, 10)
        Store.currentLesson = ""
        bar.progress = lesson.steps.size
        body.removeAllViews()
        counter.text = ""
        body.addView(card("🎉 పాఠం పూర్తయింది!\n+10 పాయింట్లు\nమొత్తం: ${Store.xp} పాయింట్లు, ${Store.streak} రోజుల వరుస 🔥", Color.parseColor("#FFF3E0"), 26f))
        Speaker.say("అమ్మా, ఈ పాఠం పూర్తయింది! మీకు పది పాయింట్లు వచ్చాయి. చాలా సంతోషం.")
        next.visibility = android.view.View.GONE
        val n = Lessons.next()
        if (n != null) body.addView(bigButton("తర్వాతి పాఠం ▶\n${n.title}", C.green) {
            startActivity(Intent(this, LessonActivity::class.java).putExtra("id", n.id)); finish()
        })
        body.addView(bigButton("ఇంటికి 🏠", C.blue) { finish() })
    }

    private fun allDone() {
        val root = column()
        root.addView(card("🏆 అమ్మా, అన్ని పాఠాలు పూర్తి చేశారు!\nఇప్పుడు ఏదైనా అడగాలంటే అమ్మ బటన్ నొక్కి మాట్లాడండి.", Color.parseColor("#FFF3E0"), 26f))
        root.addView(bigButton("ఇంటికి 🏠", C.blue) { finish() })
        scrollPage(root)
        Speaker.say("అమ్మా, అన్ని పాఠాలు పూర్తి చేశారు! చాలా గర్వంగా ఉంది.")
    }
}
