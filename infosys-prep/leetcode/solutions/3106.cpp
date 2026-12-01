// LC 3106 Lexicographically Smallest String After Operations With Constraint
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string getSmallestString(string s, int k) {
        for (char& c : s) {
            int toA = min(c - 'a', 'z' - c + 1);      // cyclic distance to 'a'
            if (toA <= k) { k -= toA; c = 'a'; }      // earliest positions matter most
            else { c -= k; k = 0; break; }            // cannot reach 'a': spend the rest going down
        }
        return s;
    }
};
// ---- tests ----
string brute(string s, int k) {
    int n = s.size(); string t(n, 'a'), best = "";
    auto dist = [](char x, char y) { int d = abs(x - y); return min(d, 26 - d); };
    function<void(int, int)> rec = [&](int i, int used) {
        if (used > k) return;
        if (i == n) { if (best.empty() || t < best) best = t; return; }
        for (char c = 'a'; c <= 'z'; c++) { t[i] = c; rec(i + 1, used + dist(s[i], c)); }
    };
    rec(0, 0); return best;
}
int main() {
    bool ok = true;
    ok &= Solution().getSmallestString("zbbz", 3) == "aaaz";
    ok &= Solution().getSmallestString("xaxcd", 4) == "aawcd";
    ok &= Solution().getSmallestString("lol", 0) == "lol";
    mt19937 rng(53);
    for (int it = 0; it < 150 && ok; it++) {
        int n = 1 + rng() % 3; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 26);
        int k = rng() % 30;
        if (Solution().getSmallestString(s, k) != brute(s, k)) ok = false;
    }
    cout << (ok ? "OK 3106" : "FAIL 3106") << "\n";
}
