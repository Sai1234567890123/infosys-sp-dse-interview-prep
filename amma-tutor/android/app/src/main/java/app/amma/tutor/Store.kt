package app.amma.tutor

import android.content.Context
import android.content.SharedPreferences
import java.text.SimpleDateFormat
import java.util.Calendar
import java.util.Date
import java.util.Locale

/** Everything Amma has learned, kept on the phone (SharedPreferences). */
object Store {
    private lateinit var sp: SharedPreferences

    fun init(c: Context) {
        if (!::sp.isInitialized) sp = c.applicationContext.getSharedPreferences("amma", Context.MODE_PRIVATE)
    }

    var serverUrl: String
        get() = sp.getString("url", "") ?: ""
        set(v) = sp.edit().putString("url", v.trim().trimEnd('/')).apply()

    var passcode: String
        get() = sp.getString("pass", "") ?: ""
        set(v) = sp.edit().putString("pass", v.trim()).apply()

    val xp: Int get() = sp.getInt("xp", 0)
    val streak: Int get() = if (lastDay() == today() || lastDay() == yesterday()) sp.getInt("streak", 0) else 0
    val talks: Int get() = sp.getInt("talks", 0)

    var currentLesson: String
        get() = sp.getString("cur", "") ?: ""
        set(v) = sp.edit().putString("cur", v).apply()

    fun done(): Set<String> = (sp.getStringSet("done", emptySet()) ?: emptySet()).toSet()

    fun markDone(id: String, gain: Int) {
        val d = done().toMutableSet()
        val first = d.add(id)
        sp.edit().putStringSet("done", d).putInt("xp", xp + if (first) gain else gain / 2).apply()
        touchDay()
    }

    fun addXp(n: Int) { sp.edit().putInt("xp", xp + n).apply(); touchDay() }

    fun countTalk() { sp.edit().putInt("talks", talks + 1).apply(); touchDay() }

    /** Last task-mode steps, shown in Settings so family can see where a task went wrong. */
    val taskLog: String get() = sp.getString("tasklog", "") ?: ""

    fun logTask(line: String) {
        val lines = (taskLog.lines().filter { it.isNotBlank() } + line.take(200)).takeLast(40)
        sp.edit().putString("tasklog", lines.joinToString("\n")).apply()
    }

    fun reset() { sp.edit().remove("done").remove("xp").remove("streak").remove("day").remove("talks").apply() }

    private fun fmt(d: Date) = SimpleDateFormat("yyyy-MM-dd", Locale.US).format(d)
    private fun today() = fmt(Date())
    private fun yesterday(): String = fmt(Calendar.getInstance().apply { add(Calendar.DAY_OF_YEAR, -1) }.time)
    private fun lastDay() = sp.getString("day", "") ?: ""

    private fun touchDay() {
        val last = lastDay()
        if (last == today()) return
        val s = if (last == yesterday()) sp.getInt("streak", 0) + 1 else 1
        sp.edit().putString("day", today()).putInt("streak", s).apply()
    }

    /** Short progress line in Telugu, sent to the AI so it knows what she already knows. */
    fun summary(): String {
        val d = done()
        val doneTitles = Lessons.all.filter { it.id in d }.joinToString(", ") { it.title }
        val next = Lessons.next()?.title ?: "అన్నీ పూర్తి"
        return "XP $xp, streak $streak days, lessons done ${d.size}/${Lessons.all.size}: $doneTitles. Next: $next"
    }

    /** Report for her son or daughter (shared on WhatsApp from Settings). */
    fun report(): String {
        val d = done()
        val sb = StringBuilder("అమ్మ ప్రగతి (Amma's progress)\n")
        sb.append("XP: $xp   Streak: $streak days   Talks with helper: $talks\n")
        sb.append("Lessons: ${d.size}/${Lessons.all.size}\n\n")
        for (u in Lessons.units) {
            sb.append("${u.title}\n")
            for (l in u.lessons) sb.append(if (l.id in d) "  ✅ " else "  ⬜ ").append(l.title).append('\n')
        }
        return sb.toString()
    }
}
