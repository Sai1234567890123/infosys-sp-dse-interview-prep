// LC 2801 Count Stepping Numbers in Range
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const int MOD = 1e9 + 7;
    string s;
    int memo[101][10][2][2];
    // pos, previous digit, tight (prefix equals bound), started (non-zero digit placed)
    int go(int pos, int prev, bool tight, bool started) {
        if (pos == (int)s.size()) return started;
        int& m = memo[pos][prev][tight][started];
        if (m != -1) return m;
        long long res = 0;
        int lim = tight ? s[pos] - '0' : 9;
        for (int d = 0; d <= lim; d++) {
            bool nt = tight && d == lim;
            if (!started) {
                res += go(pos + 1, d, nt, d != 0);      // leading zeros keep "not started"
            } else if (abs(d - prev) == 1) {
                res += go(pos + 1, d, nt, true);
            }
        }
        return m = res % MOD;
    }
    int countUpTo(const string& bound) {           // stepping numbers in [1, bound]
        s = bound;
        memset(memo, -1, sizeof memo);
        return go(0, 0, true, false);
    }
public:
    int countSteppingNumbers(string low, string high) {
        long long ans = countUpTo(high) - countUpTo(low) + MOD;
        bool lowStep = true;                       // add low back if it is itself stepping
        for (int i = 1; i < (int)low.size(); i++) if (abs(low[i] - low[i - 1]) != 1) lowStep = false;
        return (ans + lowStep) % MOD;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    ok &= s.countSteppingNumbers("1", "11") == 10; ok &= s.countSteppingNumbers("90", "101") == 2;
    auto step = [](int x) { string t = to_string(x); for (int i = 1; i < (int)t.size(); i++) if (abs(t[i] - t[i - 1]) != 1) return false; return true; };
    mt19937 rng(17);
    for (int it = 0; it < 300; it++) {
        int a = rng() % 5000 + 1, b = a + rng() % 5000; int c = 0; for (int x = a; x <= b; x++) c += step(x);
        if (s.countSteppingNumbers(to_string(a), to_string(b)) != c) ok = false;
    }
    cout << (ok ? "OK 2801" : "FAIL 2801") << endl;
}
