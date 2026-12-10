#!/bin/bash
# Runs inside the GitHub emulator job: installs the APK, drives every screen, saves screenshots.
# A fake server (backend MOCK=1) answers on the runner's port 8080, reached through `adb reverse`.
set -u
cd "$(dirname "$0")"
APK=../app/build/outputs/apk/debug/app-debug.apk
OUT=../shots; mkdir -p $OUT
PKG=app.amma.tutor
n=0; fails=0
shot() { n=$((n+1)); f=$(printf "%s/%02d_%s.png" $OUT $n "$1"); adb exec-out screencap -p > "$f"; echo "shot $f"; }
ui() { python3 ui.py "$@" || { fails=$((fails+1)); echo "FAIL: ui $*"; }; }
typein() { ui tap type-box; sleep 1; adb shell input text "$1"; sleep 0.5; ui tap send-box; }
crashcheck() { if adb logcat -d | grep -A3 "FATAL EXCEPTION" | grep -q "Process: $PKG"; then echo "CRASH:"; adb logcat -d | grep -A 25 "FATAL EXCEPTION" | head -60; fails=$((fails+1)); adb logcat -c; fi; }
home_top() { adb shell am start -n $PKG/.MainActivity >/dev/null; sleep 2; for i in 1 2 3; do adb shell input swipe 500 600 500 1700 200; done; sleep 1; }

adb shell settings put global window_animation_scale 0
adb shell settings put global transition_animation_scale 0
adb shell settings put global animator_duration_scale 1
adb install -r -g $APK || exit 1
adb reverse tcp:8080 tcp:8080
TODAY=$(date +%F)
cat > /tmp/amma.xml <<XML
<?xml version='1.0' encoding='utf-8' standalone='yes' ?>
<map>
    <string name="url">http://127.0.0.1:8080</string>
    <string name="pass">test</string>
    <string name="family">Abbayi|9999999999</string>
    <int name="xp" value="135" />
    <int name="streak" value="4" />
    <int name="talks" value="12" />
    <string name="day">$TODAY</string>
    <set name="done"><string>u1l1</string><string>u1l2</string><string>u1l3</string><string>u1l4</string><string>u2l1</string></set>
    <string name="reminders">[{"id":1,"h":20,"m":0,"text":"BP మాత్ర వేసుకోండి","daily":true}]</string>
</map>
XML
adb push /tmp/amma.xml /data/local/tmp/amma.xml
adb shell run-as $PKG sh -c "'mkdir -p shared_prefs && cp /data/local/tmp/amma.xml shared_prefs/amma.xml'"
adb shell run-as $PKG ls shared_prefs
adb shell settings put secure enabled_accessibility_services $PKG/$PKG.AmmaAccessibilityService
adb shell settings put secure accessibility_enabled 1
adb logcat -c

# 1. Home
adb shell am start -W -n $PKG/.MainActivity
sleep 6
shot home_top
adb shell input swipe 500 1500 500 700 400; sleep 1; shot home_tiles
crashcheck

# 2. Typed question answered on the phone (no internet): time
home_top
typein "time"; sleep 3; shot typed_time_offline
# 3. Typed question answered by the (fake) AI server
typein "hello%samma"; sleep 4; shot typed_ai_reply
# 4. Example chip
ui tap "వాట్సాప్‌లో ఫోటో"; sleep 4; shot chip_example
crashcheck

# 5. Task mode: the helper opens Android Settings and taps Display by itself
home_top
typein "settings%sdisplay"; sleep 20
shot task_settings_display
ui has "Brightness level" || ui has "Dark theme" || { echo "FAIL: task did not open Display"; fails=$((fails+1)); }
crashcheck

# 6. Floating helper button over other apps
adb shell input keyevent KEYCODE_HOME; sleep 2; shot bubble_on_homescreen

# 7. Lessons
home_top; adb shell input keyevent KEYCODE_BACK; adb shell am start -n $PKG/.MainActivity >/dev/null; sleep 1
adb shell input swipe 500 1600 500 500 400; sleep 1; adb shell input swipe 500 1600 500 900 400; sleep 1
ui tap "అన్ని పాఠాలు"; sleep 3; shot lessons_list
adb shell input keyevent KEYCODE_BACK; sleep 1
ui tap "ఈరోజు పాఠం"; sleep 4; shot lesson_today
adb shell input keyevent KEYCODE_BACK; sleep 1
crashcheck

# 8. Reminders tile, call tile
ui tap "నా గుర్తులు"; sleep 2; shot reminders_spoken
ui tap "Abbayiకి ఫోన్"; sleep 3; shot call_family_dialer
adb shell input keyevent KEYCODE_BACK; sleep 1
crashcheck

# 9. Camera question screen
home_top; adb shell input swipe 500 1500 500 700 400; sleep 1
ui tap "చూపించి అడగండి"; sleep 4; shot vision_screen
adb shell input keyevent KEYCODE_BACK; sleep 1; adb shell input keyevent KEYCODE_BACK; sleep 1
crashcheck

# 10. Settings for son
home_top; for i in 1 2 3; do adb shell input swipe 500 1600 500 400 200; done; sleep 1
ui tap "Settings for son"; sleep 3; shot settings_1
adb shell input swipe 500 1600 500 500 400; sleep 1; shot settings_2
adb shell input swipe 500 1600 500 500 400; sleep 1; shot settings_3
for i in 1 2 3 4 5 6; do adb shell input swipe 500 1600 500 400 200; done; sleep 1; shot settings_task_log
crashcheck

adb logcat -d > $OUT/logcat.txt
echo "fails=$fails"
echo $fails > $OUT/fails.txt
exit 0
