// LC 3443 Maximum Manhattan Distance After K Changes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxDistance(string s, int k) {
        int cnt[128] = {0}, best = 0;
        for (char ch : s) {
            cnt[(int)ch]++;
            int steps = cnt['N'] + cnt['S'] + cnt['E'] + cnt['W'];
            // aim at one of the 4 diagonal quadrants: moves toward it are "good", the rest "bad"
            const char* pairs[4] = {"NE", "NW", "SE", "SW"};
            for (auto p : pairs) {
                int good = cnt[(int)p[0]] + cnt[(int)p[1]];
                int bad = steps - good;
                int fix = min(k, bad);                    // each change turns a -1 into a +1
                best = max(best, good - bad + 2 * fix);
            }
        }
        return best;
    }
};
// ---- tests ----
int brute(const string& s, int k) {
    int n = s.size(), best = 0; const string D = "NSEW";
    vector<int> pick(n, 0);
    int total = 1; for (int i = 0; i < n; i++) total *= 4;
    for (int code = 0; code < total; code++) {
        int c = code, changes = 0; string t = s;
        for (int i = 0; i < n; i++) { t[i] = D[c % 4]; c /= 4; if (t[i] != s[i]) changes++; }
        if (changes > k) continue;
        int x = 0, y = 0;
        for (char ch : t) { if (ch == 'N') y++; else if (ch == 'S') y--; else if (ch == 'E') x++; else x--; best = max(best, abs(x) + abs(y)); }
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().maxDistance("NWSE", 1) == 3;
    ok &= Solution().maxDistance("NSWWEW", 3) == 6;
    mt19937 rng(5);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6; string s; for (int i = 0; i < n; i++) s += "NSEW"[rng() % 4];
        int k = rng() % (n + 1);
        if (Solution().maxDistance(s, k) != brute(s, k)) { ok = false; cout << s << " " << k << "\n"; }
    }
    cout << (ok ? "OK 3443" : "FAIL 3443") << "\n";
}
