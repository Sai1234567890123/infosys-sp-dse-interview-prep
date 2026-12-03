// LC 1344 Angle Between Hands of a Clock
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    double angleClock(int hour, int minutes) {
        double minuteAngle = minutes * 6.0;                        // 360 / 60 degrees per minute
        double hourAngle = (hour % 12) * 30.0 + minutes * 0.5;     // 30 per hour + 0.5 per minute
        double diff = fabs(hourAngle - minuteAngle);
        return min(diff, 360.0 - diff);                            // the smaller of the two angles
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto close = [](double a, double b) { return fabs(a - b) < 1e-5; };
    ok &= close(Solution().angleClock(12, 30), 165);
    ok &= close(Solution().angleClock(3, 30), 75);
    ok &= close(Solution().angleClock(3, 15), 7.5);
    // brute: start at 12:00 and tick minute by minute, moving both hands
    double h = 0, m = 0;
    for (int t = 0; t < 12 * 60 && ok; t++) {
        int hour = t / 60 == 0 ? 12 : t / 60, minute = t % 60;
        double d = fabs(h - m); d = min(d, 360 - d);
        if (!close(Solution().angleClock(hour, minute), d)) ok = false;
        h += 0.5; m += 6; if (m >= 360) m -= 360;
    }
    cout << (ok ? "OK 1344" : "FAIL 1344") << "\n";
}
