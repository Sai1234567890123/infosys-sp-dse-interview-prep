// LC 2162 Minimum Cost to Set Cooking Time
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // cost of typing the digits of the 4-digit display mm:ss, skipping leading zeros
    long long cost(int mm, int ss, int startAt, int moveCost, int pushCost) {
        int d[4] = {mm / 10, mm % 10, ss / 10, ss % 10};
        int i = 0;
        while (i < 4 && d[i] == 0) i++;           // leading zeros need not be pushed
        long long c = 0; int cur = startAt;
        for (; i < 4; i++) {
            if (d[i] != cur) { c += moveCost; cur = d[i]; }
            c += pushCost;
        }
        return c;
    }
public:
    int minCostSetTime(int startAt, int moveCost, int pushCost, int targetSeconds) {
        long long best = LLONG_MAX;
        for (int mm = 0; mm <= 99; mm++) {        // try every minute value; seconds must fit in 0..99
            int ss = targetSeconds - 60 * mm;
            if (ss < 0 || ss > 99) continue;
            best = min(best, cost(mm, ss, startAt, moveCost, pushCost));
        }
        return best;
    }
};
// ---- tests ----
long long brute(int st, int mv, int pu, int t) {
    long long best = LLONG_MAX;
    for (int len = 1; len <= 4; len++) {
        int lim = 1; for (int k = 0; k < len; k++) lim *= 10;
        for (int v = 0; v < lim; v++) {                 // every digit sequence of this length
            string s = to_string(v); s = string(len - s.size(), '0') + s;
            int full = v; int mm = full / 100, ss = full % 100;
            if (mm * 60 + ss != t) continue;
            long long c = 0; int cur = st;
            for (char ch : s) { if (ch - '0' != cur) { c += mv; cur = ch - '0'; } c += pu; }
            best = min(best, c);
        }
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().minCostSetTime(1, 2, 1, 600) == 6;
    ok &= Solution().minCostSetTime(0, 1, 2, 76) == 6;
    mt19937 rng(37);
    for (int it = 0; it < 300 && ok; it++) {
        int st = rng() % 10, mv = 1 + rng() % 5, pu = 1 + rng() % 5, t = 1 + rng() % 6039;
        if (Solution().minCostSetTime(st, mv, pu, t) != brute(st, mv, pu, t)) ok = false;
    }
    cout << (ok ? "OK 2162" : "FAIL 2162") << "\n";
}
