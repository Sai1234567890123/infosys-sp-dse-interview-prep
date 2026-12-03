// LC 991 Broken Calculator
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int brokenCalc(int startValue, int target) {
        // work backwards from target with the inverse operations: halve (if even) or add 1
        int ops = 0;
        while (target > startValue) {
            if (target % 2 == 0) target /= 2;   // halving early is always at least as good
            else target++;                      // odd: the only inverse move is +1
            ops++;
        }
        return ops + (startValue - target);     // now target <= startValue: only +1 steps remain (decrements forward)
    }
};
// ---- tests ----
int brute(int s, int t) {   // forward BFS on a bounded range
    int LIM = 4 * max(s, t) + 4;
    vector<int> d(LIM + 1, -1); queue<int> q; q.push(s); d[s] = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (u == t) return d[u];
        for (int v : {u * 2, u - 1}) if (v >= 0 && v <= LIM && d[v] == -1) { d[v] = d[u] + 1; q.push(v); }
    }
    return -1;
}
int main() {
    bool ok = true;
    ok &= Solution().brokenCalc(2, 3) == 2;
    ok &= Solution().brokenCalc(5, 8) == 2;
    ok &= Solution().brokenCalc(3, 10) == 3;
    mt19937 rng(991);
    for (int it = 0; it < 500 && ok; it++) {
        int s = 1 + rng() % 60, t = 1 + rng() % 200;
        if (Solution().brokenCalc(s, t) != brute(s, t)) { ok = false; cout << "FAIL 991 brute " << s << " " << t << "\n"; }
    }
    cout << (ok ? "OK 991" : "FAIL 991") << "\n";
}
