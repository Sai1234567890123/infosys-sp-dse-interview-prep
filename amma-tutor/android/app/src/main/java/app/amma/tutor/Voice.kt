package app.amma.tutor

import android.content.Context
import android.content.Intent
import android.os.Bundle
import android.os.Handler
import android.os.Looper
import android.speech.RecognitionListener
import android.speech.RecognizerIntent
import android.speech.SpeechRecognizer
import android.speech.tts.TextToSpeech
import android.speech.tts.UtteranceProgressListener
import java.util.Locale
import java.util.concurrent.ConcurrentHashMap

val mainHandler = Handler(Looper.getMainLooper())

/** The phone's own text-to-speech (Google Telugu voice). Free and works offline once installed. */
object Speaker : TextToSpeech.OnInitListener {
    private var tts: TextToSpeech? = null
    private var ready = false
    var teluguOk = false; private set
    private val pending = mutableListOf<Triple<String, String, (() -> Unit)?>>()
    private val callbacks = ConcurrentHashMap<String, () -> Unit>()
    private var n = 0
    var rate = 0.85f

    fun init(c: Context) {
        if (tts == null) tts = TextToSpeech(c.applicationContext, this)
        CloudVoice.init(c)
    }

    override fun onInit(status: Int) {
        val t = tts ?: return
        if (status != TextToSpeech.SUCCESS) return
        val r = t.setLanguage(Locale("te", "IN"))
        teluguOk = r >= TextToSpeech.LANG_AVAILABLE
        t.setSpeechRate(rate)
        t.setOnUtteranceProgressListener(object : UtteranceProgressListener() {
            override fun onStart(id: String?) {}
            override fun onDone(id: String?) { val cb = id?.let { callbacks.remove(it) } ?: return; mainHandler.post { cb() } }
            @Deprecated("old api") override fun onError(id: String?) { onDone(id) }
            override fun onError(id: String?, code: Int) { onDone(id) }
        })
        ready = true
        val p = pending.toList(); pending.clear()
        p.forEach { say(it.first, it.second, it.third) }
    }

    /** lang "te" = Telugu, "en" = Indian English. Queued after whatever is speaking.
     *  Uses the Gemini dialect voice when it's turned on in Settings, else the phone's own voice. */
    fun say(text: String, lang: String = "te", onDone: (() -> Unit)? = null) {
        if (text.isBlank()) { onDone?.let { mainHandler.post { it() } }; return }
        if (CloudVoice.on) { CloudVoice.say(text, lang, onDone); return }
        sayLocal(text, lang, onDone)
    }

    /** Always the phone's own voice (used for reading her screen aloud: that text never leaves the phone). */
    fun sayLocal(text: String, lang: String = "te", onDone: (() -> Unit)? = null) {
        val t = tts
        if (t == null || !ready) { pending.add(Triple(text, lang, onDone)); return }
        t.setLanguage(if (lang == "en") Locale("en", "IN") else Locale("te", "IN"))
        t.setSpeechRate(rate)
        val id = "u${n++}"
        if (onDone != null) callbacks[id] = onDone
        val res = t.speak(text, TextToSpeech.QUEUE_ADD, Bundle(), id)
        if (res != TextToSpeech.SUCCESS && onDone != null) { callbacks.remove(id); mainHandler.post { onDone() } }
    }

    fun stop() { tts?.stop(); callbacks.clear(); CloudVoice.stop() }
}

/** The phone's own speech recognizer (Google). lang "te-IN" for Telugu, "en-IN" for English practice. */
class Ear(private val ctx: Context) {
    private var sr: SpeechRecognizer? = null
    var busy = false; private set

    fun listen(lang: String, onState: (String) -> Unit, onResult: (String?, Int) -> Unit) {
        if (busy) return
        if (!SpeechRecognizer.isRecognitionAvailable(ctx)) { onResult(null, -100); return }
        Speaker.stop()
        busy = true
        sr?.destroy()
        val r = SpeechRecognizer.createSpeechRecognizer(ctx)
        sr = r
        r.setRecognitionListener(object : RecognitionListener {
            override fun onReadyForSpeech(p: Bundle?) { onState("listening") }
            override fun onBeginningOfSpeech() { onState("hearing") }
            override fun onRmsChanged(v: Float) {}
            override fun onBufferReceived(b: ByteArray?) {}
            override fun onEndOfSpeech() { onState("thinking") }
            override fun onPartialResults(p: Bundle?) {}
            override fun onEvent(t: Int, p: Bundle?) {}
            override fun onError(code: Int) { finish(); onResult(null, code) }
            override fun onResults(b: Bundle?) {
                val list = b?.getStringArrayList(SpeechRecognizer.RESULTS_RECOGNITION)
                finish(); onResult(list?.firstOrNull(), 0)
            }
        })
        val i = Intent(RecognizerIntent.ACTION_RECOGNIZE_SPEECH).apply {
            putExtra(RecognizerIntent.EXTRA_LANGUAGE_MODEL, RecognizerIntent.LANGUAGE_MODEL_FREE_FORM)
            putExtra(RecognizerIntent.EXTRA_LANGUAGE, lang)
            putExtra(RecognizerIntent.EXTRA_LANGUAGE_PREFERENCE, lang)
            putExtra(RecognizerIntent.EXTRA_MAX_RESULTS, 3)
            putExtra(RecognizerIntent.EXTRA_CALLING_PACKAGE, ctx.packageName)
            // she may speak slowly with pauses
            putExtra(RecognizerIntent.EXTRA_SPEECH_INPUT_COMPLETE_SILENCE_LENGTH_MILLIS, 2500L)
            putExtra(RecognizerIntent.EXTRA_SPEECH_INPUT_POSSIBLY_COMPLETE_SILENCE_LENGTH_MILLIS, 2500L)
        }
        r.startListening(i)
    }

    private fun finish() { busy = false; val old = sr; sr = null; mainHandler.post { old?.destroy() } }

    fun cancel() { sr?.cancel(); finish() }
}

fun earError(code: Int): String = when (code) {
    -100 -> "అమ్మా, ఫోన్‌లో Google మాట వినే సౌకర్యం లేదు. అబ్బాయిని అడగండి."
    SpeechRecognizer.ERROR_NO_MATCH, SpeechRecognizer.ERROR_SPEECH_TIMEOUT -> "అమ్మా, వినబడలేదు. బటన్ నొక్కి మళ్ళీ నెమ్మదిగా చెప్పండి."
    SpeechRecognizer.ERROR_NETWORK, SpeechRecognizer.ERROR_NETWORK_TIMEOUT -> "అమ్మా, ఇంటర్నెట్ లేదు. వైఫై లేదా డేటా ఆన్ చేయండి."
    SpeechRecognizer.ERROR_INSUFFICIENT_PERMISSIONS -> "అమ్మా, మైక్ అనుమతి లేదు. అబ్బాయిని అడగండి."
    else -> "అమ్మా, మళ్ళీ ప్రయత్నించండి."
}
