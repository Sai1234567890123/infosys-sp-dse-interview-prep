package app.amma.tutor

import android.app.AlarmManager
import android.app.NotificationChannel
import android.app.NotificationManager
import android.app.PendingIntent
import android.content.BroadcastReceiver
import android.content.Context
import android.content.Intent
import java.util.Calendar

/** A gentle daily reminder at 11 AM: "అమ్మా, ఈరోజు పాఠం చేద్దామా?" */
class ReminderReceiver : BroadcastReceiver() {
    companion object {
        fun schedule(c: Context) {
            val am = c.getSystemService(Context.ALARM_SERVICE) as AlarmManager
            val pi = PendingIntent.getBroadcast(c, 7, Intent(c, ReminderReceiver::class.java).setAction("app.amma.tutor.REMIND"),
                PendingIntent.FLAG_IMMUTABLE or PendingIntent.FLAG_UPDATE_CURRENT)
            val at = Calendar.getInstance().apply {
                set(Calendar.HOUR_OF_DAY, 11); set(Calendar.MINUTE, 0); set(Calendar.SECOND, 0)
                if (timeInMillis <= System.currentTimeMillis()) add(Calendar.DAY_OF_YEAR, 1)
            }
            am.setInexactRepeating(AlarmManager.RTC_WAKEUP, at.timeInMillis, AlarmManager.INTERVAL_DAY, pi)
        }
    }

    override fun onReceive(c: Context, i: Intent) {
        if (i.action == Intent.ACTION_BOOT_COMPLETED) { Store.init(c); schedule(c); Reminders.rescheduleAll(c); return }
        if (i.action == "app.amma.tutor.ITEM") { Store.init(c); Reminders.fire(c, i.getIntExtra("id", -1)); return }
        val nm = c.getSystemService(Context.NOTIFICATION_SERVICE) as NotificationManager
        nm.createNotificationChannel(NotificationChannel("remind", "Daily lesson", NotificationManager.IMPORTANCE_DEFAULT))
        val open = PendingIntent.getActivity(c, 8, Intent(c, MainActivity::class.java), PendingIntent.FLAG_IMMUTABLE)
        val n = android.app.Notification.Builder(c, "remind")
            .setSmallIcon(R.drawable.ic_launcher)
            .setContentTitle("అమ్మా, ఈరోజు పాఠం చేద్దామా? 📖")
            .setContentText("ఐదు నిమిషాలు చాలు. ఇక్కడ నొక్కండి.")
            .setContentIntent(open).setAutoCancel(true).build()
        try { nm.notify(1, n) } catch (_: SecurityException) {}
    }
}
