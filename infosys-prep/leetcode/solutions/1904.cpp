// LC 1904 The Number of Full Rounds You Have Played
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfRounds(string loginTime, string logoutTime) {
        auto mins = [](const string& t) { return stoi(t.substr(0, 2)) * 60 + stoi(t.substr(3, 2)); };
        int in = mins(loginTime), out = mins(logoutTime);
        if (out < in) out += 24 * 60;                // played past midnight
        int firstStart = (in + 14) / 15;             // first round starting at or after login (ceil)
        int lastEnd = out / 15;                      // last round boundary at or before logout (floor)
        return max(0, lastEnd - firstStart);         // can be negative inside one 15-minute slot
    }
};
// ---- tests ----
int brute(int in, int out) {
    if (out < in) out += 1440;
    int c = 0;
    for (int k = 0; k < 192; k++) if (15 * k >= in && 15 * k + 15 <= out) c++;
    return c;
}
string fmt(int m) { string h = to_string(m / 60), mm = to_string(m % 60); return (h.size() < 2 ? "0" + h : h) + ":" + (mm.size() < 2 ? "0" + mm : mm); }
int main() {
    bool ok = true;
    ok &= Solution().numberOfRounds("09:31", "10:14") == 1;
    ok &= Solution().numberOfRounds("21:30", "03:00") == 22;
    mt19937 rng(43);
    for (int it = 0; it < 1000 && ok; it++) {
        int a = rng() % 1440, b = rng() % 1440; if (a == b) continue;
        if (rng() % 3 == 0) b = (a + rng() % 30) % 1440;
        if (a == b) continue;
        if (Solution().numberOfRounds(fmt(a), fmt(b)) != brute(a, b)) { ok = false; cout << fmt(a) << " " << fmt(b) << "\n"; }
    }
    cout << (ok ? "OK 1904" : "FAIL 1904") << "\n";
}
