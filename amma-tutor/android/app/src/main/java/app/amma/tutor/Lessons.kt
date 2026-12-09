package app.amma.tutor

import android.content.Context
import org.json.JSONArray
import org.json.JSONObject

class Step(o: JSONObject) {
    val t: String = o.optString("t", "say")          // say, tap, do, quiz, repeat, type
    val te: String = o.optString("te")                // Telugu text to show and speak
    val en: String = o.optString("en")                // English phrase (repeat)
    val read: String = o.optString("read")            // English phrase written in Telugu letters
    val mean: String = o.optString("mean")            // meaning in Telugu
    val opts: List<String> = o.optJSONArray("opts").strings()
    val ans: Int = o.optInt("ans", 0)
    val why: String = o.optString("why")
    val target: String = o.optString("target")        // text to type
    val pkgs: List<String> = o.optJSONArray("pkgs").strings()  // "do": any of these apps opened
    val home: Boolean = o.optBoolean("home", false)   // "do": she went to the home screen
    val long: Boolean = o.optBoolean("long", false)   // "tap": long press practice
    val hint: String = o.optString("hint")
}

class Lesson(o: JSONObject, val unit: String) {
    val id: String = o.getString("id")
    val title: String = o.getString("title")
    val steps: List<Step> = o.getJSONArray("steps").let { a -> (0 until a.length()).map { Step(a.getJSONObject(it)) } }
}

class Section(val title: String, val lessons: List<Lesson>)

fun JSONArray?.strings(): List<String> = if (this == null) emptyList() else (0 until length()).map { getString(it) }

/** The course, from assets/lessons.json. Lessons unlock one after another, like Duolingo. */
object Lessons {
    var units: List<Section> = emptyList(); private set
    var all: List<Lesson> = emptyList(); private set

    fun load(c: Context) {
        if (all.isNotEmpty()) return
        val txt = c.assets.open("lessons.json").bufferedReader(Charsets.UTF_8).use { it.readText() }
        val arr = JSONObject(txt).getJSONArray("units")
        units = (0 until arr.length()).map { i ->
            val u = arr.getJSONObject(i)
            val title = u.getString("title")
            val ls = u.getJSONArray("lessons")
            Section(title, (0 until ls.length()).map { Lesson(ls.getJSONObject(it), title) })
        }
        all = units.flatMap { it.lessons }
    }

    fun next(): Lesson? { val d = Store.done(); return all.firstOrNull { it.id !in d } }
    fun byId(id: String?): Lesson? = all.firstOrNull { it.id == id }
    fun unlocked(l: Lesson): Boolean = l.id in Store.done() || l.id == next()?.id
}
