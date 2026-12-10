package app.amma.tutor

import android.content.Context
import android.media.AudioFormat
import android.media.AudioRecord
import android.media.MediaPlayer
import android.media.MediaRecorder
import android.util.Base64
import org.json.JSONObject
import java.io.ByteArrayOutputStream
import java.io.File
import java.net.HttpURLConnection
import java.net.URL
import java.nio.ByteBuffer
import java.nio.ByteOrder
import java.security.MessageDigest
import java.util.concurrent.Callable
import java.util.concurrent.ConcurrentHashMap
import java.util.concurrent.CountDownLatch
import java.util.concurrent.Executors
import java.util.concurrent.Future
import java.util.concurrent.LinkedBlockingQueue
import java.util.concurrent.TimeUnit
import kotlin.concurrent.thread
import kotlin.math.sqrt

/**
 * Gemini natural voice: Telugu in her dialect (Telangana, Godavari, Rayalaseema, Uttarandhra),
 * made on our server with Gemini TTS. Lines are cached on the phone, so lesson lines are fetched once.
 * If the internet or server fails, the phone's own Telugu voice speaks instead.
 */
object CloudVoice {
    private class Item(val text: String, val lang: String, val onDone: (() -> Unit)?, val gen: Int, val file: Future<File?>)

    private lateinit var app: Context
    private val queue = LinkedBlockingQueue<Item>()
    @Volatile private var gen = 0
    @Volatile private var player: MediaPlayer? = null
    @Volatile private var playing: CountDownLatch? = null
    private var started = false

    val on: Boolean get() = Store.voiceMode == "cloud" && Store.serverUrl.isNotEmpty()

    fun init(c: Context) {
        if (started) return
        app = c.applicationContext; started = true
        thread(name = "cloud-voice", isDaemon = true) { while (true) runCatching { work(queue.take()) } }
    }

    private val pool = Executors.newFixedThreadPool(2)
    private val inflight = ConcurrentHashMap<String, Future<File?>>()

    /** Speed: split a reply into sentences and fetch them all at once, so the first sentence
     *  starts playing while the rest are still being made. */
    fun say(text: String, lang: String, onDone: (() -> Unit)?) {
        val parts = sentences(text)
        parts.forEachIndexed { i, t -> queue.add(Item(t, lang, if (i == parts.lastIndex) onDone else null, gen, prefetch(t, lang))) }
    }

    fun sentences(text: String): List<String> {
        val out = mutableListOf<String>()
        for (raw in text.split(Regex("(?<=[.!?।])\\s+"))) {
            val t = raw.trim(); if (t.isEmpty()) continue
            if (out.isNotEmpty() && (out.last().length < 25 || t.length < 12)) out[out.lastIndex] = out.last() + " " + t else out.add(t)
        }
        return out.ifEmpty { listOf(text) }
    }

    fun prefetch(text: String, lang: String): Future<File?> {
        val k = key(text, lang)
        return inflight.computeIfAbsent(k) { pool.submit(Callable { try { fetch(text, lang) } finally { inflight.remove(k) } }) }
    }

    private fun key(text: String, lang: String): String {
        val code = if (lang.startsWith("en")) "en-IN" else "te-IN"
        return MessageDigest.getInstance("SHA-1").digest("$text|${Store.dialect}|${Store.voiceName}|$code".toByteArray())
            .joinToString("") { "%02x".format(it) }
    }

    fun stop() {
        gen++; queue.clear()
        mainHandler.post { runCatching { player?.stop(); player?.release() }; player = null }
        playing?.countDown()
    }

    private fun work(it: Item) {
        if (it.gen != gen) return
        val f = runCatching { it.file.get(40, TimeUnit.SECONDS) }.getOrNull()
        if (it.gen != gen) return
        if (f == null) {   // fall back to the phone's own voice
            val done = CountDownLatch(1)
            mainHandler.post { Speaker.sayLocal(it.text, if (it.lang.startsWith("en")) "en" else "te") { done.countDown() } }
            done.await(60, TimeUnit.SECONDS)
            it.onDone?.let { cb -> mainHandler.post { cb() } }
            return
        }
        val done = CountDownLatch(1); playing = done
        mainHandler.post {
            try {
                val mp = MediaPlayer()
                mp.setDataSource(f.path)
                mp.setOnCompletionListener { m -> m.release(); if (player === m) player = null; done.countDown() }
                mp.setOnErrorListener { m, _, _ -> m.release(); if (player === m) player = null; done.countDown(); true }
                mp.prepare(); player = mp; mp.start()
            } catch (e: Exception) { done.countDown() }
        }
        done.await(120, TimeUnit.SECONDS)
        if (it.gen == gen) it.onDone?.let { cb -> mainHandler.post { cb() } }
    }

    private fun fetch(text: String, lang: String): File? {
        val code = if (lang.startsWith("en")) "en-IN" else "te-IN"
        val dir = File(app.cacheDir, "tts").apply { mkdirs() }
        val f = File(dir, "${key(text, lang)}.mp3")
        if (f.exists() && f.length() > 0) return f
        val c = URL(Store.serverUrl + "/tts").openConnection() as HttpURLConnection
        c.requestMethod = "POST"; c.doOutput = true; c.connectTimeout = 10000; c.readTimeout = 30000
        c.setRequestProperty("Content-Type", "application/json; charset=utf-8")
        c.setRequestProperty("X-Passcode", Store.passcode)
        val body = JSONObject().put("text", text).put("dialect", Store.dialect).put("voice", Store.voiceName).put("lang", code)
        c.outputStream.use { o -> o.write(body.toString().toByteArray(Charsets.UTF_8)) }
        if (c.responseCode != 200) return null
        val mp3 = JSONObject(c.inputStream.bufferedReader().use { r -> r.readText() }).optString("mp3")
        if (mp3.isEmpty()) return null
        val tmp = File(dir, "${f.name}.part")
        tmp.writeBytes(Base64.decode(mp3, Base64.DEFAULT)); tmp.renameTo(f)
        return f
    }
}

/**
 * Records her voice for Gemini to hear directly (understands every Telugu dialect and Telugu-English mix).
 * Stops by itself after she pauses. Gives a base64 WAV, or null if she said nothing.
 */
class CloudEar {
    @Volatile var busy = false; private set
    @Volatile private var cancel = false

    fun record(onState: (String) -> Unit, onResult: (String?) -> Unit) {
        if (busy) return
        busy = true; cancel = false
        Speaker.stop()
        thread(name = "cloud-ear") {
            val wav = try { capture(onState) } catch (e: Exception) { null }
            busy = false
            mainHandler.post { onResult(wav) }
        }
    }

    fun cancel() { cancel = true }

    @Suppress("MissingPermission")
    private fun capture(onState: (String) -> Unit): String? {
        val rate = 16000
        val min = AudioRecord.getMinBufferSize(rate, AudioFormat.CHANNEL_IN_MONO, AudioFormat.ENCODING_PCM_16BIT)
        val rec = AudioRecord(MediaRecorder.AudioSource.VOICE_RECOGNITION, rate, AudioFormat.CHANNEL_IN_MONO,
            AudioFormat.ENCODING_PCM_16BIT, maxOf(min, rate))
        if (rec.state != AudioRecord.STATE_INITIALIZED) { rec.release(); return null }
        val pcm = ByteArrayOutputStream()
        val buf = ShortArray(rate / 10)          // 100 ms chunks
        var noise = 0.0; var chunks = 0; var spoke = false; var quiet = 0
        rec.startRecording()
        mainHandler.post { onState("listening") }
        try {
            while (!cancel) {
                val n = rec.read(buf, 0, buf.size)
                if (n <= 0) break
                val bb = ByteBuffer.allocate(n * 2).order(ByteOrder.LITTLE_ENDIAN)
                var sum = 0.0
                for (i in 0 until n) { bb.putShort(buf[i]); sum += buf[i].toDouble() * buf[i] }
                pcm.write(bb.array())
                val rms = sqrt(sum / n); chunks++
                if (chunks <= 3) { noise = maxOf(noise, rms); continue }       // first 300 ms: room noise
                val loud = rms > maxOf(noise * 2.5, 500.0)
                if (loud) { if (!spoke) mainHandler.post { onState("hearing") }; spoke = true; quiet = 0 } else quiet++
                if (spoke && quiet >= 16) break          // 1.6 s pause after speaking = done
                if (!spoke && chunks >= 70) break        // nothing said in 7 s
                if (chunks >= 250) break                 // 25 s max
            }
        } finally { rec.stop(); rec.release() }
        mainHandler.post { onState("thinking") }
        if (!spoke || cancel) return null
        val data = pcm.toByteArray()
        val out = ByteArrayOutputStream()
        val h = ByteBuffer.allocate(44).order(ByteOrder.LITTLE_ENDIAN)
        h.put("RIFF".toByteArray()); h.putInt(36 + data.size); h.put("WAVE".toByteArray())
        h.put("fmt ".toByteArray()); h.putInt(16); h.putShort(1); h.putShort(1); h.putInt(rate); h.putInt(rate * 2)
        h.putShort(2); h.putShort(16); h.put("data".toByteArray()); h.putInt(data.size)
        out.write(h.array()); out.write(data)
        return Base64.encodeToString(out.toByteArray(), Base64.NO_WRAP)
    }
}
