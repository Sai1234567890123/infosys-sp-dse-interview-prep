package app.amma.tutor

import android.app.Activity
import android.content.Context
import android.graphics.Color
import android.graphics.Typeface
import android.graphics.drawable.GradientDrawable
import android.view.Gravity
import android.view.View
import android.view.ViewGroup
import android.widget.Button
import android.widget.LinearLayout
import android.widget.ScrollView
import android.widget.TextView

/** Big, simple, high-contrast views for someone new to phones. Built in code, no XML. */
object C {
    val orange = Color.parseColor("#E65100")
    val green = Color.parseColor("#2E7D32")
    val blue = Color.parseColor("#1565C0")
    val purple = Color.parseColor("#6A1B9A")
    val red = Color.parseColor("#C62828")
    val grey = Color.parseColor("#757575")
    val bg = Color.parseColor("#FFF8E1")
    val ink = Color.parseColor("#212121")
}

fun Context.dp(v: Int) = (v * resources.displayMetrics.density).toInt()

fun Context.rounded(color: Int, radius: Int = 20) = GradientDrawable().apply { setColor(color); cornerRadius = dp(radius).toFloat() }

fun Context.bigButton(text: String, color: Int, size: Float = 24f, onClick: () -> Unit): Button =
    Button(this).apply {
        this.text = text; textSize = size; setTextColor(Color.WHITE); isAllCaps = false
        typeface = Typeface.DEFAULT_BOLD; background = rounded(color)
        setPadding(dp(16), dp(18), dp(16), dp(18)); stateListAnimator = null
        setOnClickListener { onClick() }
        layoutParams = LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT).apply {
            topMargin = dp(8); bottomMargin = dp(8)
        }
    }

fun Context.label(text: String, size: Float = 22f, color: Int = C.ink, bold: Boolean = false): TextView =
    TextView(this).apply {
        this.text = text; textSize = size; setTextColor(color)
        if (bold) typeface = Typeface.DEFAULT_BOLD
        setPadding(dp(4), dp(6), dp(4), dp(6))
        setLineSpacing(0f, 1.15f)
    }

fun Context.column(): LinearLayout = LinearLayout(this).apply {
    orientation = LinearLayout.VERTICAL; setPadding(dp(16), dp(16), dp(16), dp(24)); gravity = Gravity.CENTER_HORIZONTAL
}

fun Activity.scrollPage(content: View): ScrollView {
    val s = ScrollView(this).apply { setBackgroundColor(C.bg); isFillViewport = true; addView(content) }
    setContentView(s)
    return s
}

fun Context.card(text: String, color: Int = Color.WHITE, size: Float = 24f): TextView = label(text, size).apply {
    background = rounded(color, 16); setPadding(dp(16), dp(16), dp(16), dp(16))
    layoutParams = LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT).apply { topMargin = dp(8); bottomMargin = dp(8) }
}

/** 0..1 how close what she said is to the English phrase (letters only, case-insensitive). */
fun similarity(a: String, b: String): Double {
    fun norm(s: String) = s.lowercase().filter { it.isLetter() || it == ' ' }.split(' ').filter { it.isNotEmpty() }
    val x = norm(a).joinToString(" "); val y = norm(b).joinToString(" ")
    if (x.isEmpty() || y.isEmpty()) return 0.0
    val d = Array(x.length + 1) { IntArray(y.length + 1) }
    for (i in 0..x.length) d[i][0] = i
    for (j in 0..y.length) d[0][j] = j
    for (i in 1..x.length) for (j in 1..y.length)
        d[i][j] = minOf(d[i - 1][j] + 1, d[i][j - 1] + 1, d[i - 1][j - 1] + if (x[i - 1] == y[j - 1]) 0 else 1)
    val edit = 1.0 - d[x.length][y.length].toDouble() / maxOf(x.length, y.length)
    val wa = norm(a).toSet(); val wb = norm(b).toSet()
    val words = wa.intersect(wb).size.toDouble() / maxOf(wa.size, wb.size)
    return maxOf(edit, words)
}

fun helperOn(c: Context): Boolean {
    val s = android.provider.Settings.Secure.getString(c.contentResolver, android.provider.Settings.Secure.ENABLED_ACCESSIBILITY_SERVICES) ?: return false
    return s.contains(c.packageName + "/") || AmmaAccessibilityService.instance != null
}
