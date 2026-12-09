package app.amma.tutor

import android.app.Activity
import android.content.Intent
import android.os.Bundle

/** The course map: every unit and lesson, ✅ done, ▶ next, 🔒 locked. */
class LessonsActivity : Activity() {
    override fun onCreate(s: Bundle?) { super.onCreate(s); Store.init(this); Lessons.load(this) }

    override fun onResume() { super.onResume(); render() }

    private fun render() {
        val root = column()
        root.addView(label("📚 అన్ని పాఠాలు", 30f, C.orange, bold = true))
        root.addView(label("⭐ ${Store.xp} పాయింట్లు   🔥 ${Store.streak} రోజులు   ✅ ${Store.done().size}/${Lessons.all.size}", 20f, C.grey))
        val done = Store.done()
        val nextId = Lessons.next()?.id
        for (u in Lessons.units) {
            root.addView(label(u.title, 24f, C.ink, bold = true).apply { setPadding(dp(4), dp(20), dp(4), dp(4)) })
            for (l in u.lessons) {
                val (icon, color) = when {
                    l.id in done -> "✅" to C.green
                    l.id == nextId -> "▶" to C.orange
                    else -> "🔒" to C.grey
                }
                root.addView(bigButton("$icon  ${l.title}", color, 20f) {
                    if (Lessons.unlocked(l)) startActivity(Intent(this, LessonActivity::class.java).putExtra("id", l.id))
                    else Speaker.say("అమ్మా, ముందు పాఠాలు పూర్తి చేస్తే ఇది తెరుచుకుంటుంది.")
                })
            }
        }
        scrollPage(root)
    }
}
