package app.amma.tutor

import android.accessibilityservice.AccessibilityService
import android.accessibilityservice.GestureDescription
import android.annotation.SuppressLint
import android.content.Intent
import android.graphics.Color
import android.graphics.Path
import android.graphics.PixelFormat
import android.graphics.Rect
import android.os.Bundle
import android.graphics.drawable.GradientDrawable
import android.view.Gravity
import android.view.MotionEvent
import android.view.View
import android.view.WindowManager
import android.view.accessibility.AccessibilityEvent
import android.view.accessibility.AccessibilityNodeInfo
import android.widget.TextView
import kotlin.math.abs

/**
 * Runs all the time once turned on (Settings > Accessibility). Shows the floating "అమ్మ" button
 * over every app. Tap it, speak Telugu, and the helper answers; it can point at a button
 * (highlight), tap it, or go Back/Home. Screen text is only read when she presses the button.
 */
class AmmaAccessibilityService : AccessibilityService() {
    companion object {
        @Volatile var instance: AmmaAccessibilityService? = null
        @Volatile var currentPkg: String = ""
        var homePkg: String = ""
        /** A lesson "do" step waits here for her to open an app or go home. */
        var watcher: ((String) -> Unit)? = null
    }

    private lateinit var wm: WindowManager
    private var bubble: TextView? = null
    private var bubbleParams: WindowManager.LayoutParams? = null
    private var mark: View? = null
    private lateinit var ear: Ear
    private var orange = Color.parseColor("#E65100")
    private var green = Color.parseColor("#2E7D32")

    override fun onServiceConnected() {
        instance = this
        Store.init(this); Lessons.load(this); Speaker.init(this)
        wm = getSystemService(WINDOW_SERVICE) as WindowManager
        ear = Ear(this)
        homePkg = Apps.homePackage(this)
        addBubble()
    }

    @Volatile private var lastChange = 0L

    /** Speed: instead of a fixed wait, go on as soon as the screen stops changing (min..max ms). */
    private fun whenSettled(minMs: Long, maxMs: Long, then: () -> Unit) {
        val start = System.currentTimeMillis()
        val check = object : Runnable {
            override fun run() {
                val now = System.currentTimeMillis()
                val quiet = now - lastChange >= 600
                if ((now - start >= minMs && quiet) || now - start >= maxMs) then() else mainHandler.postDelayed(this, 200)
            }
        }
        mainHandler.postDelayed(check, minOf(minMs, 300))
    }

    override fun onAccessibilityEvent(e: AccessibilityEvent?) {
        if (e == null) return
        if (e.packageName?.toString() != packageName) lastChange = System.currentTimeMillis()
        if (e.eventType != AccessibilityEvent.TYPE_WINDOW_STATE_CHANGED) return
        val pkg = e.packageName?.toString() ?: return
        if (pkg.contains("inputmethod") || pkg.contains("keyboard")) return
        currentPkg = pkg
        watcher?.invoke(pkg)
        // hide the button inside payment apps so she can't ask for help there by mistake
        // and inside our own app, which has its own big mic (the bubble would cover its buttons)
        bubble?.visibility = if (Apps.isMoney(pkg) || (pkg == packageName && !taskOn)) View.GONE else View.VISIBLE
    }

    override fun onInterrupt() {}

    override fun onUnbind(intent: Intent?): Boolean { cleanup(); return super.onUnbind(intent) }
    override fun onDestroy() { cleanup(); super.onDestroy() }

    private fun cleanup() {
        instance = null
        try { bubble?.let { wm.removeView(it) } } catch (_: Exception) {}
        try { mark?.let { wm.removeView(it) } } catch (_: Exception) {}
        bubble = null; mark = null
    }

    private fun dp(v: Int) = (v * resources.displayMetrics.density).toInt()

    private fun round(color: Int) = GradientDrawable().apply {
        shape = GradientDrawable.OVAL; setColor(color); setStroke(dp(3), Color.WHITE)
    }

    @SuppressLint("ClickableViewAccessibility")
    private fun addBubble() {
        val size = dp(76)
        val b = TextView(this).apply {
            text = "అమ్మ\n🎤"; textSize = 16f; setTextColor(Color.WHITE); gravity = Gravity.CENTER
            background = round(orange); elevation = dp(6).toFloat()
            contentDescription = "అమ్మ సహాయం బటన్"
        }
        val p = WindowManager.LayoutParams(
            size, size, WindowManager.LayoutParams.TYPE_ACCESSIBILITY_OVERLAY,
            WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE or WindowManager.LayoutParams.FLAG_LAYOUT_NO_LIMITS,
            PixelFormat.TRANSLUCENT
        ).apply {
            gravity = Gravity.TOP or Gravity.START
            x = resources.displayMetrics.widthPixels - size - dp(4)
            y = resources.displayMetrics.heightPixels * 55 / 100
        }
        var downX = 0f; var downY = 0f; var startX = 0; var startY = 0; var moved = false
        b.setOnTouchListener { _, ev ->
            when (ev.action) {
                MotionEvent.ACTION_DOWN -> { downX = ev.rawX; downY = ev.rawY; startX = p.x; startY = p.y; moved = false; true }
                MotionEvent.ACTION_MOVE -> {
                    val dx = ev.rawX - downX; val dy = ev.rawY - downY
                    if (abs(dx) > dp(10) || abs(dy) > dp(10)) moved = true
                    if (moved) { p.x = startX + dx.toInt(); p.y = startY + dy.toInt(); try { wm.updateViewLayout(b, p) } catch (_: Exception) {} }
                    true
                }
                MotionEvent.ACTION_UP -> {
                    val held = ev.eventTime - ev.downTime
                    if (!moved && held > 1500) sosHold() else if (!moved) talk()
                    true
                }
                else -> false
            }
        }
        try { wm.addView(b, p); bubble = b; bubbleParams = p } catch (_: Exception) {}
    }

    /** Hold the floating button 1.5 s = SOS: call the first family number at once. */
    private fun sosHold() {
        if (Store.family.isEmpty()) { Speaker.sayLocal("అమ్మా, కుటుంబం నంబర్లు ఇంకా పెట్టలేదు. 108 కి ఫోన్ చేయండి."); return }
        Speaker.sayLocal("అమ్మా, భయపడకండి. ${Store.family.first().first}కి ఫోన్ చేస్తున్నా.")
        Family.sos(this)
    }

    private fun setBubble(text: String, color: Int) { bubble?.text = text; bubble?.background = round(color) }

    /** Tap on the floating button: listen in Telugu, then answer and act. */
    @Volatile private var taskOn = false
    private val cloudEar = CloudEar()

    fun talk() {
        if (taskOn) { taskOn = false; Speaker.stop(); Speaker.say("సరే అమ్మా, ఆపేశాను."); setBubble("అమ్మ\n🎤", orange); return }
        if (ear.busy) { ear.cancel(); setBubble("అమ్మ\n🎤", orange); return }
        if (cloudEar.busy) { cloudEar.cancel(); setBubble("అమ్మ\n🎤", orange); return }
        if (Apps.isMoney(currentPkg)) { Speaker.say("అమ్మా, డబ్బుల యాప్‌లో నేను సహాయం చేయను. అబ్బాయిని అడగండి."); return }
        setBubble("వింటు\nన్నా", green)
        Assistant.warmUp()
        if (CloudVoice.on) {
            // Gemini hears her voice directly: understands every dialect and Telugu-English mix
            cloudEar.record(onState = { s -> if (s == "thinking") setBubble("ఆలో\nచిస్తు", orange) }) { wav ->
                setBubble("అమ్మ\n🎤", orange)
                if (wav == null) { Speaker.say(earError(android.speech.SpeechRecognizer.ERROR_NO_MATCH)); return@record }
                val (app, screen) = readScreen()
                Assistant.handle(this, "", "telugu", screen, app, audio = wav) { r ->
                    Speaker.say(r.say)
                    if (r.cont) runTask(r.heard.ifBlank { r.say }, r) else Assistant.perform(this, r)
                }
            }
            return
        }
        ear.listen("te-IN", onState = { s -> if (s == "thinking") setBubble("ఆలో\nచిస్తు", orange) }) { text, code ->
            setBubble("అమ్మ\n🎤", orange)
            if (text.isNullOrBlank()) { Speaker.say(earError(code)); return@listen }
            val (app, screen) = readScreen()
            Assistant.handle(this, text, "telugu", screen, app) { r ->
                Speaker.say(r.say)
                if (r.cont) runTask(text, r) else Assistant.perform(this, r)
            }
        }
    }

    /**
     * Task mode: do a job that needs several steps (open WhatsApp, find the chat, type the message).
     * One action per step, the screen is read again after each, at most 8 steps. It never presses
     * Send/Call/Pay/Delete itself: it lights that button up and she presses it.
     * Tap the floating button to stop.
     */
    fun runTask(goal: String, first: Reply) {
        taskOn = true
        setBubble("ఆపు\n✋", green)
        Store.logTask("— task: $goal")
        var lastScreen: List<String> = emptyList()
        var same = 0
        fun step(n: Int, r: Reply, retried: Boolean = false) {
            if (!taskOn) return
            Store.logTask("$n. ${r.action} '${r.value}' cont=${r.cont} | ${r.say}")
            Assistant.perform(this, r)
            if (!r.cont || n >= 25) { taskOn = false; setBubble("అమ్మ\n🎤", orange); return }
            setBubble("${n}/25\n✋ ఆపు", green)
            // apps on a slow phone need time to open; go on as soon as the screen is still
            val (minW, maxW) = if (r.action == "open_app") 1500L to 6000L else 500L to 3500L
            whenSettled(minW, maxW) {
                if (!taskOn) return@whenSettled
                val (app, screen) = readScreen()
                if ((screen.isEmpty() || currentPkg == packageName) && !retried) {
                    // still loading (or our own app is still in front): look once more
                    whenSettled(1000, 3000) { if (taskOn) step(n, Reply("", "none", "", false, true), true) }
                    return@whenSettled
                }
                Store.logTask("   screen[$app]: " + screen.take(12).joinToString(" · "))
                // stuck check: same screen 3 times in a row means the AI is going round in circles
                same = if (screen == lastScreen) same + 1 else 0
                lastScreen = screen
                if (same >= 2) {
                    taskOn = false; setBubble("అమ్మ\n🎤", orange)
                    Store.logTask("   stopped: screen not changing")
                    Speaker.say("అమ్మా, ఇక్కడ ముందుకు వెళ్లలేకపోతున్నా. స్క్రీన్ చూసి, మళ్ళీ అడగండి.")
                    return@whenSettled
                }
                if (Apps.isMoney(currentPkg)) { taskOn = false; setBubble("అమ్మ\n🎤", orange); Speaker.say("అమ్మా, డబ్బుల యాప్‌లో నేను చేయను."); return@whenSettled }
                Assistant.handle(this, goal, "telugu", screen, app, goal = goal, step = n + 1) { next ->
                    if (!taskOn) return@handle
                    if (next.say.isNotBlank()) Speaker.say(next.say)
                    step(n + 1, next)
                }
            }
        }
        step(1, first)
    }

    /** Read the visible text aloud with the phone's own voice. Nothing is sent anywhere. */
    fun readAloud() {
        val root = rootInActiveWindow ?: return
        val lines = LinkedHashSet<String>()
        walk(root, 0) { n ->
            if (!n.isVisibleToUser || n.isPassword) return@walk
            val t = n.text?.toString()?.trim().orEmpty()
            if (t.length > 1 && lines.size < 40) lines.add(t)
        }
        if (lines.isEmpty()) { Speaker.sayLocal("అమ్మా, ఇక్కడ చదవడానికి ఏమీ లేదు."); return }
        Speaker.stop()
        lines.forEach { Speaker.sayLocal(it, if (it.count { c -> c in 'a'..'z' || c in 'A'..'Z' } > it.length / 2) "en" else "te") }
    }

    /** Type text into the box on screen (she asked the helper to write a message). */
    fun typeText(text: String): Boolean {
        if (Apps.isMoney(currentPkg)) return false
        val root = rootInActiveWindow ?: return false
        var box: AccessibilityNodeInfo? = root.findFocus(AccessibilityNodeInfo.FOCUS_INPUT)?.takeIf { it.isEditable }
        if (box == null) walk(root, 0) { n -> if (box == null && n.isEditable && n.isVisibleToUser && !n.isPassword) box = n }
        val b = box ?: return false
        if (b.isPassword) return false
        b.performAction(AccessibilityNodeInfo.ACTION_FOCUS)
        val args = Bundle().apply { putCharSequence(AccessibilityNodeInfo.ACTION_ARGUMENT_SET_TEXT_CHARSEQUENCE, text) }
        return b.performAction(AccessibilityNodeInfo.ACTION_SET_TEXT, args)
    }

    fun scroll(down: Boolean): Boolean {
        val root = rootInActiveWindow ?: return false
        var list: AccessibilityNodeInfo? = null
        walk(root, 0) { n -> if (list == null && n.isScrollable && n.isVisibleToUser) list = n }
        val l = list ?: return false
        return l.performAction(if (down) AccessibilityNodeInfo.ACTION_SCROLL_FORWARD else AccessibilityNodeInfo.ACTION_SCROLL_BACKWARD)
    }

    /** Visible button names (and, outside chat apps, visible text) for the AI to guide her. */
    fun readScreen(): Pair<String, List<String>> {
        val root = rootInActiveWindow ?: return "" to emptyList()
        val pkg = root.packageName?.toString() ?: ""
        val app = Apps.label(this, pkg)
        if (Apps.isMoney(pkg)) return app to emptyList()
        val chat = Apps.isPrivate(pkg)
        val out = LinkedHashSet<String>()
        walk(root, 0) { n ->
            if (!n.isVisibleToUser || n.isPassword) return@walk
            val txt = n.text?.toString()?.trim().orEmpty()
            val cd = n.contentDescription?.toString()?.trim().orEmpty()
            val id = n.viewIdResourceName?.substringAfter('/')?.trim().orEmpty()
            val label = when {
                n.isEditable -> "[typing box] " + (if (txt.isNotEmpty()) txt.take(30) else n.hintText?.toString() ?: id)
                n.isClickable -> txt.ifEmpty { cd }.ifEmpty { if (id.isNotEmpty()) "[id:$id]" else "" }
                chat -> ""                          // never send message text from chat apps
                else -> txt.ifEmpty { cd }
            }
            if (label.isNotBlank() && out.size < 60) out.add(label.take(60))
        }
        return app to out.toList()
    }

    private fun walk(n: AccessibilityNodeInfo?, depth: Int, f: (AccessibilityNodeInfo) -> Unit) {
        if (n == null || depth > 30) return
        f(n)
        for (i in 0 until n.childCount) walk(n.getChild(i), depth + 1, f)
    }

    private fun find(label: String): AccessibilityNodeInfo? {
        val root = rootInActiveWindow ?: return null
        val want = label.trim().removePrefix("[typing box]").removePrefix("[id:").removeSuffix("]").trim().lowercase()
        if (want.isEmpty()) return null
        var exact: AccessibilityNodeInfo? = null
        var partial: AccessibilityNodeInfo? = null
        walk(root, 0) { n ->
            if (!n.isVisibleToUser || exact != null) return@walk
            val txt = n.text?.toString()?.trim()?.lowercase().orEmpty()
            val cd = n.contentDescription?.toString()?.trim()?.lowercase().orEmpty()
            val hint = n.hintText?.toString()?.trim()?.lowercase().orEmpty()
            val id = n.viewIdResourceName?.substringAfter('/')?.lowercase().orEmpty()
            if (txt == want || cd == want || hint == want || id == want) exact = n
            else if (partial == null && listOf(txt, cd, hint).any { it.isNotEmpty() && (it.contains(want) || (want.length > 8 && want.contains(it))) }) partial = n
        }
        return exact ?: partial
    }

    /** Press the keyboard's search/enter key (Android 11+). On Android 10 the AI taps a suggestion instead. */
    fun pressEnter(): Boolean {
        if (android.os.Build.VERSION.SDK_INT < 30) return false
        val box = rootInActiveWindow?.findFocus(AccessibilityNodeInfo.FOCUS_INPUT) ?: return false
        return box.performAction(AccessibilityNodeInfo.AccessibilityAction.ACTION_IME_ENTER.id)
    }

    /** Draw a blinking yellow box around the button she should tap (she taps it herself). */
    fun highlight(label: String): Boolean {
        if (Apps.isMoney(currentPkg)) return false
        val n = find(label) ?: return false
        val r = Rect(); n.getBoundsInScreen(r)
        if (r.isEmpty) return false
        clearMark()
        val pad = dp(8)
        val v = View(this).apply {
            background = GradientDrawable().apply {
                setColor(Color.argb(50, 255, 235, 59)); setStroke(dp(5), Color.parseColor("#FFD600")); cornerRadius = dp(12).toFloat()
            }
        }
        val p = WindowManager.LayoutParams(
            r.width() + pad * 2, r.height() + pad * 2, WindowManager.LayoutParams.TYPE_ACCESSIBILITY_OVERLAY,
            WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE or WindowManager.LayoutParams.FLAG_NOT_TOUCHABLE or
                WindowManager.LayoutParams.FLAG_LAYOUT_NO_LIMITS or WindowManager.LayoutParams.FLAG_LAYOUT_IN_SCREEN,
            PixelFormat.TRANSLUCENT
        ).apply { gravity = Gravity.TOP or Gravity.START; x = r.left - pad; y = r.top - pad }
        try { wm.addView(v, p); mark = v } catch (_: Exception) { return false }
        var on = true
        val blink = object : Runnable {
            var times = 0
            override fun run() {
                if (mark !== v) return
                on = !on; v.alpha = if (on) 1f else 0.25f
                if (++times < 16) mainHandler.postDelayed(this, 450) else clearMark()
            }
        }
        mainHandler.postDelayed(blink, 450)
        return true
    }

    private fun clearMark() { try { mark?.let { wm.removeView(it) } } catch (_: Exception) {}; mark = null }

    /** Tap a button for her (only when she asks "you do it"). */
    fun tap(label: String): Boolean {
        if (Apps.isMoney(currentPkg)) return false
        val n = find(label) ?: return false
        if (n.isPassword) return false
        var c: AccessibilityNodeInfo? = n
        while (c != null && !c.isClickable) c = c.parent
        if (c != null && c.performAction(AccessibilityNodeInfo.ACTION_CLICK)) return true
        val r = Rect(); n.getBoundsInScreen(r)
        if (r.isEmpty) return false
        val path = Path().apply { moveTo(r.exactCenterX(), r.exactCenterY()) }
        val g = GestureDescription.Builder().addStroke(GestureDescription.StrokeDescription(path, 0, 80)).build()
        return dispatchGesture(g, null, null)
    }

    fun back(): Boolean = performGlobalAction(GLOBAL_ACTION_BACK)
    fun home(): Boolean = performGlobalAction(GLOBAL_ACTION_HOME)

    /** After a lesson task is done in another app, bring the lesson back to the front. */
    fun bringLessonBack() {
        val i = Intent(this, LessonActivity::class.java)
            .addFlags(Intent.FLAG_ACTIVITY_NEW_TASK or Intent.FLAG_ACTIVITY_REORDER_TO_FRONT or Intent.FLAG_ACTIVITY_SINGLE_TOP)
        try { startActivity(i) } catch (_: Exception) {}
    }
}
