package app.amma.tutor

import android.content.Context
import android.content.Intent
import android.media.AudioManager
import org.json.JSONArray
import org.json.JSONObject
import java.net.HttpURLConnection
import java.net.URL
import java.text.SimpleDateFormat
import java.util.Date
import java.util.Locale

class Reply(val say: String, val action: String = "none", val value: String = "", val lessonDone: Boolean = false,
            val cont: Boolean = false, val heard: String = "", val netFail: Boolean = false)

/**
 * The brain. Simple commands are handled on the phone with no internet (open WhatsApp, back,
 * home, time, volume, lesson, progress). Everything else goes to our small Cloud Run server,
 * which asks a cheap Gemini model and returns a Telugu reply plus an optional screen action.
 */
object Assistant {
    private val history = ArrayDeque<Pair<String, String>>()   // role, text
    /** Last thing the helper said, for "మళ్ళీ చెప్పు" (say it again) and the replay button. */
    @Volatile var lastSay: String = ""
    @Volatile private var lastWarm = 0L

    /** Speed: wake the server up (Cloud Run sleeps when idle) while she is still speaking. */
    fun warmUp() {
        val url = Store.serverUrl
        if (url.isEmpty() || System.currentTimeMillis() - lastWarm < 60_000) return
        lastWarm = System.currentTimeMillis()
        Thread {
            runCatching {
                val c = URL("$url/health").openConnection() as HttpURLConnection
                c.connectTimeout = 8000; c.readTimeout = 15000
                c.inputStream.use { it.readBytes() }
            }.onFailure { lastWarm = 0L }
        }.start()
    }

    private val openWords = listOf("తెరు", "తెరవ", "తీయ", "ఓపెన్", "పెట్టు", "చూపించు", "వెళ్ళు", "వెళ్లు", "open", "start", "చేయి", "చెయ్యి", "చెయ్")

    /** Words that mean "do it for me": the AI may run several steps (task mode). */
    /** Buttons the helper must never press by itself: she checks and presses them. */
    private val dangerEn = Regex("\\b(send|call|video call|voice call|pay|buy|order|place order|checkout|proceed to pay|delete|block|install|share|forward|remove|uninstall)\\b", RegexOption.IGNORE_CASE)
    private val dangerTe = listOf("పంపు", "పంపండి", "కాల్ చేయ", "కొను", "కొనండి", "ఆర్డర్", "చెల్లించు", "తొలగించు")

    fun isDangerous(label: String): Boolean = dangerEn.containsMatchIn(label) || dangerTe.any { label.contains(it) }

    fun handle(ctx: Context, text: String, mode: String, screen: List<String>, app: String,
               image: String = "", goal: String = "", step: Int = 0, audio: String = "", cb: (Reply) -> Unit) {
        if (step == 0) Store.countTalk()
        if (mode == "telugu" && image.isEmpty() && goal.isEmpty() && audio.isEmpty()) offline(ctx, text)?.let { remember(text, it.say); lastSay = it.say; cb(it); return }
        if (Store.serverUrl.isEmpty()) {
            cb(Reply("అమ్మా, ఈ ప్రశ్నకి ఇంటర్నెట్ సహాయం కావాలి. అబ్బాయిని సెట్టింగ్స్‌లో సర్వర్ పెట్టమని చెప్పండి.")); return
        }
        val lesson = Lessons.byId(Store.currentLesson)?.title ?: ""
        Thread {
            val t0 = System.currentTimeMillis()
            var r = online(text, mode, screen, app, lesson, image, goal, step, audio)
            if (r.netFail && System.currentTimeMillis() - t0 < 10_000) { Thread.sleep(1500); r = online(text, mode, screen, app, lesson, image, goal, step, audio) }  // one quiet retry
            if (r.say.isNotBlank()) lastSay = r.say
            if (goal.isEmpty()) remember(text.ifEmpty { r.heard }, r.say)
            mainHandler.post { cb(r) }
        }.start()
    }

    private fun remember(user: String, reply: String) {
        history.addLast("user" to user); history.addLast("model" to reply)
        while (history.size > 12) history.removeFirst()
    }

    private fun has(t: String, vararg words: String) = words.any { t.contains(it) }

    fun offline(ctx: Context, raw: String): Reply? {
        val t = raw.lowercase().trim()
        if (has(t, "వెనక్కి", "వెనకకు", "వెనుకకు", "go back") || t == "back") return Reply("సరే అమ్మా, వెనక్కి వెళ్తున్నా.", "back")
        if (has(t, "హోమ్", "హోం", "మొదటి స్క్రీన్", "home")) return Reply("సరే అమ్మా, మొదటి స్క్రీన్‌కి వెళ్తున్నా.", "home")
        if (has(t, "ఆపు", "ఆపేయ", "stop")) return Reply("సరే అమ్మా.", "stop")
        if (lastSay.isNotEmpty() && has(t, "మళ్ళీ చెప్పు", "మళ్లీ చెప్పు", "మళ్ళి చెప్పు", "ఇంకోసారి చెప్పు", "repeat", "say again"))
            return Reply(lastSay)
        if (has(t, "టైం", "టైమ్", "సమయం", "ఎన్ని గంటలు", "time")) {
            val now = SimpleDateFormat("h:mm", Locale.US).format(Date())
            return Reply("అమ్మా, ఇప్పుడు సమయం $now.")
        }
        if (has(t, "సౌండ్ పెంచు", "సౌండ్ ఎక్కువ", "వాల్యూమ్ పెంచు", "volume up")) {
            (ctx.getSystemService(Context.AUDIO_SERVICE) as AudioManager).adjustStreamVolume(AudioManager.STREAM_MUSIC, AudioManager.ADJUST_RAISE, AudioManager.FLAG_SHOW_UI)
            return Reply("సౌండ్ పెంచాను అమ్మా. ఫోన్ కుడి వైపు పై బటన్ నొక్కినా పెరుగుతుంది.")
        }
        if (has(t, "సౌండ్ తగ్గించు", "సౌండ్ తక్కువ", "వాల్యూమ్ తగ్గించు", "volume down")) {
            (ctx.getSystemService(Context.AUDIO_SERVICE) as AudioManager).adjustStreamVolume(AudioManager.STREAM_MUSIC, AudioManager.ADJUST_LOWER, AudioManager.FLAG_SHOW_UI)
            return Reply("సౌండ్ తగ్గించాను అమ్మా. ఫోన్ కుడి వైపు కింది బటన్ నొక్కినా తగ్గుతుంది.")
        }
        if (has(t, "ఎంత నేర్చుకున్న", "ఏం నేర్చుకున్న", "ప్రగతి", "progress", "నా పాయింట్లు")) {
            val d = Store.done().size
            val next = Lessons.next()?.title
            return Reply("అమ్మా, మీరు ${Lessons.all.size} పాఠాల్లో $d పూర్తి చేశారు. మీకు ${Store.xp} పాయింట్లు ఉన్నాయి." +
                (if (next != null) " తర్వాతి పాఠం: $next." else " అన్ని పాఠాలు పూర్తయ్యాయి! చాలా బాగా చేశారు."))
        }
        if (has(t, "ఎమర్జెన్సీ", "emergency", "కాపాడండి", "కాపాడు", "ఒంట్లో బాలేదు", "కళ్ళు తిరుగుతున్నా") && Store.family.isNotEmpty())
            return Reply("అమ్మా, భయపడకండి. ${Store.family.first().first}కి ఇప్పుడే ఫోన్ చేస్తున్నా.", "sos", Store.family.first().first)
        if (has(t, "చదివి వినిపించు", "చదివి చెప్పు", "ఏం రాసి ఉంది", "read this"))
            return Reply("సరే అమ్మా, చదువుతున్నా.", "read_screen")
        Store.family.firstOrNull { f -> t.contains(f.first.lowercase()) && has(t, "ఫోన్", "కాల్", "call") }?.let { f ->
            return Reply("సరే అమ్మా, ${f.first} నంబర్ పెడుతున్నా. ఆకుపచ్చ బటన్ నొక్కండి.", "call_family", f.first)
        }
        if (has(t, "ఇది ఏంటి", "ఇది ఏమిటి", "కెమెరాతో చూ", "కెమెరాలో చూ", "ఎక్స్‌పైరీ", "ఎక్స్పైరీ", "గడువు తేదీ", "expiry", "what is this"))
            return Reply("సరే అమ్మా, కెమెరా తెరుస్తున్నా. చూపించి అడగండి.", "vision")
        if (has(t, "పాఠం", "నేర్పించు", "నేర్పు", "lesson", "class")) return Reply("సరే అమ్మా, పాఠం మొదలుపెడదాం.", "lesson")
        if (has(t, "ఇంగ్లీష్", "english")) return null  // let the AI teach English
        val app = Apps.detect(t)
        if (app != null && has(t, *openWords.toTypedArray())) return Reply("సరే అమ్మా, తెరుస్తున్నా.", "open_app", app)
        return null
    }

    private fun online(text: String, mode: String, screen: List<String>, app: String, lesson: String,
                       image: String, goal: String, step: Int, audio: String): Reply {
        return try {
            val body = JSONObject()
                .put("text", text).put("mode", mode).put("app", app).put("lesson", lesson)
                .put("progress", Store.summary())
                .put("screen", JSONArray(screen))
                .put("history", JSONArray(history.map { JSONObject().put("role", it.first).put("text", it.second) }))
                .put("image", image).put("goal", goal).put("step", step).put("audio", audio)
                .put("dialect", Store.dialect).put("family", JSONArray(Store.family.map { it.first }))
            val c = URL(Store.serverUrl + "/chat").openConnection() as HttpURLConnection
            c.requestMethod = "POST"; c.connectTimeout = 15000; c.readTimeout = if (image.isEmpty() && audio.isEmpty()) 30000 else 60000; c.doOutput = true
            c.setRequestProperty("Content-Type", "application/json; charset=utf-8")
            c.setRequestProperty("X-Passcode", Store.passcode)
            c.outputStream.use { it.write(body.toString().toByteArray(Charsets.UTF_8)) }
            if (c.responseCode == 401) return Reply("అమ్మా, సర్వర్ పాస్‌కోడ్ తప్పు. అబ్బాయిని చూడమని చెప్పండి.")
            if (c.responseCode != 200) return Reply("అమ్మా, ఇప్పుడు సర్వర్ పని చేయడం లేదు. కాసేపాగి మళ్ళీ అడగండి.")
            val o = JSONObject(c.inputStream.bufferedReader(Charsets.UTF_8).use { it.readText() })
            val a = o.optJSONObject("action") ?: JSONObject()
            Reply(o.optString("say", "అమ్మా, మళ్ళీ చెప్పండి."), a.optString("type", "none"), a.optString("value", ""),
                o.optBoolean("lesson_done"), o.optBoolean("continue"), o.optString("heard"))
        } catch (e: Exception) {
            Reply("అమ్మా, ఇంటర్నెట్ లేదు. వైఫై లేదా మొబైల్ డేటా ఆన్ చేసి మళ్ళీ అడగండి.", netFail = true)
        }
    }

    /** Do what the reply asks: open an app, point at a button, tap, back, home, start a lesson. */
    fun perform(ctx: Context, r: Reply) {
        val svc = AmmaAccessibilityService.instance
        when (r.action) {
            "open_app" -> if (!Apps.open(ctx, r.value)) Speaker.say("అమ్మా, ఆ యాప్ ఈ ఫోన్‌లో దొరకలేదు.")
            "back" -> svc?.back() ?: needHelper()
            "home" -> svc?.home() ?: needHelper()
            "highlight" -> if (svc == null) needHelper() else if (!svc.highlight(r.value)) Speaker.say("అమ్మా, ఆ బటన్ స్క్రీన్ మీద కనబడలేదు.")
            "tap" -> when {
                svc == null -> needHelper()
                isDangerous(r.value) -> { svc.highlight(r.value); Speaker.say("అమ్మా, పేరు సరిగ్గా ఉందో చూసి, మెరుస్తున్న బటన్ మీరే నొక్కండి.") }
                !svc.tap(r.value) -> Speaker.say("అమ్మా, ఆ బటన్ నేను నొక్కలేకపోయాను.")
            }
            "type" -> if (svc == null) needHelper() else if (!svc.typeText(r.value)) Speaker.say("అమ్మా, టైప్ చేసే పెట్టె దొరకలేదు.")
            "enter" -> if (svc == null) needHelper() else svc.pressEnter()
            "scroll_down" -> svc?.scroll(true) ?: needHelper()
            "scroll_up" -> svc?.scroll(false) ?: needHelper()
            "read_screen" -> if (svc == null) needHelper() else svc.readAloud()
            "call_family" -> if (!Family.dial(ctx, r.value)) Speaker.say("అమ్మా, ఆ పేరు నా దగ్గర లేదు. అబ్బాయిని సెట్టింగ్స్‌లో నంబర్ పెట్టమనండి.")
            "sos" -> if (!Family.sos(ctx, r.value)) Speaker.say("అమ్మా, కుటుంబం నంబర్లు ఇంకా పెట్టలేదు. 108 కి ఫోన్ చేయండి.")
            "reminder" -> Reminders.addFromAi(ctx, r.value) ?: Speaker.say("అమ్మా, సమయం సరిగా అర్థం కాలేదు. మళ్ళీ చెప్పండి.")
            "vision" -> ctx.startActivity(Intent(ctx, VisionActivity::class.java).addFlags(Intent.FLAG_ACTIVITY_NEW_TASK))
            "stop" -> Speaker.stop()
            "lesson" -> ctx.startActivity(Intent(ctx, LessonActivity::class.java).addFlags(Intent.FLAG_ACTIVITY_NEW_TASK))
        }
    }

    private fun needHelper() = Speaker.say("అమ్మా, దీనికి సహాయం బటన్ ఆన్ చేయాలి. అబ్బాయిని అడగండి.")
}
