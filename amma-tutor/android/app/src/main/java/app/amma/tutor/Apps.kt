package app.amma.tutor

import android.content.Context
import android.content.Intent
import android.content.pm.PackageManager
import android.provider.MediaStore
import android.provider.Settings

/** Opening apps by name, and the lists of apps the helper must be careful with. */
object Apps {
    /** app key -> words she might say (Telugu and English) */
    val names: LinkedHashMap<String, List<String>> = linkedMapOf(
        "whatsapp" to listOf("వాట్సాప్", "వాట్సప్", "వాట్స్ యాప్", "వాట్సాప్‌", "whatsapp", "whats app"),
        "youtube" to listOf("యూట్యూబ్", "యూ ట్యూబ్", "యుట్యూబ్", "youtube", "you tube"),
        "camera" to listOf("కెమెరా", "కేమెరా", "camera"),
        "gallery" to listOf("గ్యాలరీ", "ఫోటోలు", "ఫొటోలు", "gallery", "photos"),
        "contacts" to listOf("కాంటాక్ట్", "నంబర్లు", "contacts"),
        "phone" to listOf("ఫోన్ యాప్", "డయల్", "కాల్ చేయ", "కాల్ చెయ", "phone", "dialer", "call"),
        "messages" to listOf("మెసేజ్", "మెసేజెస్", "sms", "messages"),
        "settings" to listOf("సెట్టింగ్", "సెట్టింగ్స్", "settings"),
        "chrome" to listOf("క్రోమ్", "గూగుల్", "chrome", "google"),
        "maps" to listOf("మ్యాప్", "మ్యాప్స్", "maps"),
        "clock" to listOf("అలారం", "గడియారం", "alarm", "clock"),
        "calculator" to listOf("క్యాలిక్యులేటర్", "లెక్కలు", "calculator"),
        "meesho" to listOf("మీషో", "మీ షో", "మీసో", "meesho"),
        "amazon" to listOf("అమెజాన్", "అమేజాన్", "amazon"),
        "flipkart" to listOf("ఫ్లిప్‌కార్ట్", "ఫ్లిప్కార్ట్", "ఫ్లిప్ కార్ట్", "flipkart"),
        "instagram" to listOf("ఇన్‌స్టా", "ఇన్స్టా", "instagram"),
        "facebook" to listOf("ఫేస్‌బుక్", "ఫేస్బుక్", "facebook"),
    )

    /** Payment, UPI and bank apps: the helper never reads or touches these. */
    private val money = setOf(
        "com.phonepe.app", "net.one97.paytm", "com.google.android.apps.nbu.paisa.user", "in.org.npci.upiapp",
        "com.sbi.lotusintouch", "com.sbi.SBIFreedomPlus", "com.csam.icici.bank.imobile", "com.snapwork.hdfc",
        "com.axis.mobile", "com.mobikwik_new", "com.freecharge.android",
        "com.dreamplug.androidapp", "com.whatsapp.payments"
    )

    fun isMoney(pkg: String?): Boolean {
        if (pkg == null) return false
        val p = pkg.lowercase()
        return p in money.map { it.lowercase() } || p.contains("bank") || p.contains("upi") || p.contains(".pay")
    }

    /** Chat and mail apps: only button names are read, never message text. */
    private val chatApps = setOf(
        "com.whatsapp", "com.whatsapp.w4b", "com.google.android.apps.messaging", "com.android.mms",
        "com.google.android.gm", "org.telegram.messenger", "com.instagram.android", "com.facebook.katana",
        "com.facebook.orca", "com.truecaller", "com.android.dialer", "com.google.android.dialer"
    )

    fun isPrivate(pkg: String?): Boolean = pkg != null && pkg in chatApps

    fun detect(text: String): String? {
        val t = text.lowercase()
        return names.entries.firstOrNull { e -> e.value.any { t.contains(it) } }?.key
    }

    fun open(ctx: Context, name: String): Boolean {
        val pm = ctx.packageManager
        val key = names.keys.firstOrNull { it == name.lowercase() } ?: detect(name) ?: name.lowercase()
        val i: Intent? = when (key) {
            "whatsapp" -> pm.getLaunchIntentForPackage("com.whatsapp") ?: pm.getLaunchIntentForPackage("com.whatsapp.w4b")
            "youtube" -> pm.getLaunchIntentForPackage("com.google.android.youtube")
            "camera" -> Intent(MediaStore.INTENT_ACTION_STILL_IMAGE_CAMERA)
            "gallery" -> Intent.makeMainSelectorActivity(Intent.ACTION_MAIN, Intent.CATEGORY_APP_GALLERY)
            "contacts" -> Intent.makeMainSelectorActivity(Intent.ACTION_MAIN, Intent.CATEGORY_APP_CONTACTS)
            "phone" -> Intent(Intent.ACTION_DIAL)
            "messages" -> Intent.makeMainSelectorActivity(Intent.ACTION_MAIN, Intent.CATEGORY_APP_MESSAGING)
            "settings" -> Intent(Settings.ACTION_SETTINGS)
            "chrome" -> pm.getLaunchIntentForPackage("com.android.chrome")
                ?: Intent.makeMainSelectorActivity(Intent.ACTION_MAIN, Intent.CATEGORY_APP_BROWSER)
            "maps" -> pm.getLaunchIntentForPackage("com.google.android.apps.maps")
                ?: Intent.makeMainSelectorActivity(Intent.ACTION_MAIN, Intent.CATEGORY_APP_MAPS)
            "clock" -> Intent(android.provider.AlarmClock.ACTION_SHOW_ALARMS)
            "calculator" -> Intent.makeMainSelectorActivity(Intent.ACTION_MAIN, Intent.CATEGORY_APP_CALCULATOR)
            "meesho" -> pm.getLaunchIntentForPackage("com.meesho.supply") ?: byLabel(pm, "meesho")
            "amazon" -> pm.getLaunchIntentForPackage("in.amazon.mShop.android.shopping") ?: byLabel(pm, "amazon")
            "flipkart" -> pm.getLaunchIntentForPackage("com.flipkart.android") ?: byLabel(pm, "flipkart")
            "instagram" -> pm.getLaunchIntentForPackage("com.instagram.android")
            "facebook" -> pm.getLaunchIntentForPackage("com.facebook.katana") ?: pm.getLaunchIntentForPackage("com.facebook.lite")
            else -> byLabel(pm, name)
        } ?: byLabel(pm, name)
        if (i == null) return false
        if (i.`package` != null && isMoney(i.`package`)) return false
        return try {
            ctx.startActivity(i.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK)); true
        } catch (e: Exception) { false }
    }

    private fun byLabel(pm: PackageManager, name: String): Intent? {
        val want = name.trim().lowercase()
        if (want.isEmpty()) return null
        val launcher = Intent(Intent.ACTION_MAIN).addCategory(Intent.CATEGORY_LAUNCHER)
        val hit = pm.queryIntentActivities(launcher, 0).firstOrNull {
            val label = it.loadLabel(pm).toString().lowercase()
            label == want || label.contains(want) || want.contains(label)
        } ?: return null
        if (isMoney(hit.activityInfo.packageName)) return null
        return pm.getLaunchIntentForPackage(hit.activityInfo.packageName)
    }

    fun label(ctx: Context, pkg: String?): String {
        if (pkg.isNullOrEmpty()) return ""
        return try {
            val pm = ctx.packageManager
            pm.getApplicationLabel(pm.getApplicationInfo(pkg, 0)).toString()
        } catch (e: Exception) { pkg }
    }

    fun homePackage(ctx: Context): String {
        val i = Intent(Intent.ACTION_MAIN).addCategory(Intent.CATEGORY_HOME)
        return ctx.packageManager.resolveActivity(i, PackageManager.MATCH_DEFAULT_ONLY)?.activityInfo?.packageName ?: ""
    }
}
