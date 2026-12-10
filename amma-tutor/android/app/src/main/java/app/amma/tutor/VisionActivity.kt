package app.amma.tutor

import android.Manifest
import android.app.Activity
import android.content.Intent
import android.content.pm.PackageManager
import android.graphics.Bitmap
import android.graphics.BitmapFactory
import android.graphics.Color
import android.graphics.Matrix
import android.media.ExifInterface
import android.os.Bundle
import android.provider.MediaStore
import android.util.Base64
import android.view.ViewGroup
import android.widget.ImageView
import android.widget.LinearLayout
import androidx.core.content.FileProvider
import java.io.ByteArrayOutputStream
import java.io.File

/**
 * Guided vision: she takes a photo (expiry date, medicine strip, bill, what's in the fridge) and
 * asks in Telugu. The photo goes to the same Gemini brain, which answers in Telugu.
 * A photo instead of live video: about ₹0.1 a question and smooth on a 4 GB phone.
 */
class VisionActivity : Activity() {
    private lateinit var ear: Ear
    private lateinit var photoView: ImageView
    private lateinit var answers: LinearLayout
    private var photoB64 = ""
    private var photoFile: File? = null

    override fun onCreate(s: Bundle?) {
        super.onCreate(s)
        Store.init(this); Lessons.load(this); Speaker.init(this)
        ear = Ear(this)
        val root = column()
        root.addView(label("📷 చూపించి అడగండి", 30f, C.orange, bold = true))
        root.addView(label("ఏదైనా వస్తువు, మందుల కాగితం, గడువు తేదీ, బిల్లు ఫోటో తీసి అడగండి.", 20f, C.grey))
        photoView = ImageView(this).apply {
            adjustViewBounds = true; scaleType = ImageView.ScaleType.FIT_CENTER
            layoutParams = LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, dp(320))
        }
        root.addView(photoView)
        root.addView(bigButton("📷 ఫోటో తీయండి", C.orange, 26f) { takePhoto() })
        root.addView(bigButton("🎤 దీని గురించి అడగండి", C.purple, 24f) { askByVoice() })
        root.addView(bigButton("❓ ఇది ఏమిటి? చదివి చెప్పు", C.blue, 22f) {
            ask("ఇది ఏమిటి? దీని మీద ఏదైనా రాసి ఉంటే, గడువు తేదీ ఉంటే చదివి చెప్పు.")
        })
        answers = LinearLayout(this).apply { orientation = LinearLayout.VERTICAL }
        root.addView(answers)
        scrollPage(root)
        if (s == null) {
            Speaker.say("అమ్మా, ఆరెంజ్ బటన్ నొక్కి, కెమెరాని వస్తువు వైపు పెట్టి, తెల్ల బటన్ నొక్కండి.")
            takePhoto()
        }
    }

    private fun takePhoto() {
        val dir = File(cacheDir, "photos").apply { mkdirs() }
        val f = File(dir, "photo.jpg")
        photoFile = f
        val uri = FileProvider.getUriForFile(this, "app.amma.tutor.files", f)
        val i = Intent(MediaStore.ACTION_IMAGE_CAPTURE)
            .putExtra(MediaStore.EXTRA_OUTPUT, uri)
            .addFlags(Intent.FLAG_GRANT_WRITE_URI_PERMISSION or Intent.FLAG_GRANT_READ_URI_PERMISSION)
        try { startActivityForResult(i, 5) } catch (e: Exception) { Speaker.say("అమ్మా, కెమెరా తెరుచుకోలేదు.") }
    }

    @Deprecated("simple and fine for this app")
    override fun onActivityResult(req: Int, res: Int, data: Intent?) {
        super.onActivityResult(req, res, data)
        if (req != 5 || res != RESULT_OK) return
        val f = photoFile ?: File(File(cacheDir, "photos"), "photo.jpg")
        val bmp = load(f) ?: run { Speaker.say("అమ్మా, ఫోటో రాలేదు. మళ్ళీ తీయండి."); return }
        photoView.setImageBitmap(bmp)
        val out = ByteArrayOutputStream()
        bmp.compress(Bitmap.CompressFormat.JPEG, 82, out)
        photoB64 = Base64.encodeToString(out.toByteArray(), Base64.NO_WRAP)
        answers.removeAllViews()
        Speaker.say("ఫోటో వచ్చింది అమ్మా. ఊదా బటన్ నొక్కి ఏం కావాలో అడగండి. లేదా నీలం బటన్ నొక్కండి.")
    }

    /** Read the photo at about 1280 px on the long side, turned the right way up. */
    private fun load(f: File): Bitmap? {
        if (!f.exists() || f.length() == 0L) return null
        val o = BitmapFactory.Options().apply { inJustDecodeBounds = true }
        BitmapFactory.decodeFile(f.path, o)
        var sample = 1
        while (maxOf(o.outWidth, o.outHeight) / (sample * 2) >= 1280) sample *= 2
        val b = BitmapFactory.decodeFile(f.path, BitmapFactory.Options().apply { inSampleSize = sample }) ?: return null
        val deg = when (ExifInterface(f.path).getAttributeInt(ExifInterface.TAG_ORIENTATION, ExifInterface.ORIENTATION_NORMAL)) {
            ExifInterface.ORIENTATION_ROTATE_90 -> 90f
            ExifInterface.ORIENTATION_ROTATE_180 -> 180f
            ExifInterface.ORIENTATION_ROTATE_270 -> 270f
            else -> 0f
        }
        val scale = minOf(1f, 1280f / maxOf(b.width, b.height))
        if (deg == 0f && scale == 1f) return b
        val m = Matrix().apply { postScale(scale, scale); postRotate(deg) }
        return Bitmap.createBitmap(b, 0, 0, b.width, b.height, m, true)
    }

    private fun askByVoice() {
        if (photoB64.isEmpty()) { Speaker.say("అమ్మా, ముందు ఆరెంజ్ బటన్ నొక్కి ఫోటో తీయండి."); return }
        if (checkSelfPermission(Manifest.permission.RECORD_AUDIO) != PackageManager.PERMISSION_GRANTED) {
            requestPermissions(arrayOf(Manifest.permission.RECORD_AUDIO), 1); return
        }
        Speaker.say("అడగండి అమ్మా.") {
            ear.listen("te-IN", onState = {}) { text, code ->
                if (text.isNullOrBlank()) { Speaker.say(earError(code)); return@listen }
                ask(text)
            }
        }
    }

    private fun ask(q: String) {
        if (photoB64.isEmpty()) { Speaker.say("అమ్మా, ముందు ఆరెంజ్ బటన్ నొక్కి ఫోటో తీయండి."); return }
        answers.addView(card("🙋 $q", Color.parseColor("#F3E5F5"), 20f), 0)
        Speaker.say("చూస్తున్నా అమ్మా, ఒక్క నిమిషం.")
        Assistant.handle(this, q, "telugu", emptyList(), "Camera", image = photoB64) { r ->
            answers.addView(card(r.say, Color.parseColor("#E8F5E9"), 22f), 0)
            Speaker.stop(); Speaker.say(r.say)
        }
    }
}
