package app.amma.tutor

import android.app.AlarmManager
import android.app.NotificationChannel
import android.app.NotificationManager
import android.app.PendingIntent
import android.content.Context
import android.content.Intent
import android.net.Uri
import android.os.Build
import org.json.JSONArray
import org.json.JSONObject
import java.util.Calendar

/** Spoken reminders she sets by voice: "రాత్రి 8 కి BP మాత్ర గుర్తు చెయ్యి". */
object Reminders {
    class Rem(val id: Int, val hour: Int, val minute: Int, val text: String, val daily: Boolean)

    fun all(): List<Rem> {
        val a = JSONArray(Store.remindersJson)
        return (0 until a.length()).map { a.getJSONObject(it) }.map {
            Rem(it.getInt("id"), it.getInt("h"), it.getInt("m"), it.getString("text"), it.optBoolean("daily", true))
        }
    }

    private fun save(list: List<Rem>) {
        Store.remindersJson = JSONArray(list.map {
            JSONObject().put("id", it.id).put("h", it.hour).put("m", it.minute).put("text", it.text).put("daily", it.daily)
        }).toString()
    }

    /** value from the AI: {"time":"20:00","text":"...","daily":true}. Returns a Telugu confirmation or null. */
    fun addFromAi(c: Context, value: String): String? {
        val o = runCatching { JSONObject(value) }.getOrNull() ?: return null
        val t = o.optString("time").split(":")
        val h = t.getOrNull(0)?.trim()?.toIntOrNull() ?: return null
        val m = t.getOrNull(1)?.trim()?.toIntOrNull() ?: 0
        if (h !in 0..23 || m !in 0..59) return null
        val text = o.optString("text").ifBlank { "గుర్తు చేస్తున్నా అమ్మా" }
        val r = Rem((System.currentTimeMillis() % 1_000_000).toInt(), h, m, text, o.optBoolean("daily", true))
        save(all() + r)
        schedule(c, r)
        return text
    }

    fun clear(c: Context) {
        val am = c.getSystemService(Context.ALARM_SERVICE) as AlarmManager
        all().forEach { am.cancel(pi(c, it.id)) }
        save(emptyList())
    }

    fun rescheduleAll(c: Context) = all().forEach { schedule(c, it) }

    private fun pi(c: Context, id: Int): PendingIntent = PendingIntent.getBroadcast(c, 1000 + id,
        Intent(c, ReminderReceiver::class.java).setAction("app.amma.tutor.ITEM").putExtra("id", id),
        PendingIntent.FLAG_IMMUTABLE or PendingIntent.FLAG_UPDATE_CURRENT)

    fun schedule(c: Context, r: Rem) {
        val am = c.getSystemService(Context.ALARM_SERVICE) as AlarmManager
        val at = Calendar.getInstance().apply {
            set(Calendar.HOUR_OF_DAY, r.hour); set(Calendar.MINUTE, r.minute); set(Calendar.SECOND, 0); set(Calendar.MILLISECOND, 0)
            if (timeInMillis <= System.currentTimeMillis()) add(Calendar.DAY_OF_YEAR, 1)
        }.timeInMillis
        if (Build.VERSION.SDK_INT >= 31 && !am.canScheduleExactAlarms())
            am.setAndAllowWhileIdle(AlarmManager.RTC_WAKEUP, at, pi(c, r.id))
        else am.setExactAndAllowWhileIdle(AlarmManager.RTC_WAKEUP, at, pi(c, r.id))
    }

    /** Alarm time: notification + say it aloud twice. Daily ones are set again for tomorrow. */
    fun fire(c: Context, id: Int) {
        val r = all().firstOrNull { it.id == id } ?: return
        val nm = c.getSystemService(Context.NOTIFICATION_SERVICE) as NotificationManager
        nm.createNotificationChannel(NotificationChannel("pills", "Reminders", NotificationManager.IMPORTANCE_HIGH))
        val open = PendingIntent.getActivity(c, 9, Intent(c, MainActivity::class.java), PendingIntent.FLAG_IMMUTABLE)
        val n = android.app.Notification.Builder(c, "pills").setSmallIcon(R.drawable.ic_launcher)
            .setContentTitle("⏰ అమ్మా, గుర్తు!").setContentText(r.text).setContentIntent(open).setAutoCancel(true).build()
        try { nm.notify(2000 + id, n) } catch (_: SecurityException) {}
        Store.init(c); Speaker.init(c)
        Speaker.sayLocal("అమ్మా, గుర్తు చేస్తున్నా. ${r.text}")
        Speaker.sayLocal("మళ్ళీ చెప్తున్నా. ${r.text}")
        if (r.daily) schedule(c, r) else save(all().filter { it.id != id })
    }
}

/** Family calls. call_family opens the dialer (she presses green); SOS calls straight away. */
object Family {
    fun find(name: String): Pair<String, String>? {
        val f = Store.family
        val n = name.trim().lowercase()
        return f.firstOrNull { it.first.lowercase() == n } ?: f.firstOrNull { n.contains(it.first.lowercase()) || it.first.lowercase().contains(n) }
    }

    fun dial(c: Context, name: String): Boolean {
        val p = find(name) ?: return false
        c.startActivity(Intent(Intent.ACTION_DIAL, Uri.parse("tel:${p.second}")).addFlags(Intent.FLAG_ACTIVITY_NEW_TASK))
        return true
    }

    fun sos(c: Context, name: String = ""): Boolean {
        val p = (if (name.isNotBlank()) find(name) else null) ?: Store.family.firstOrNull() ?: return false
        val canCall = c.checkSelfPermission(android.Manifest.permission.CALL_PHONE) == android.content.pm.PackageManager.PERMISSION_GRANTED
        val i = Intent(if (canCall) Intent.ACTION_CALL else Intent.ACTION_DIAL, Uri.parse("tel:${p.second}"))
        c.startActivity(i.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK))
        return true
    }
}
