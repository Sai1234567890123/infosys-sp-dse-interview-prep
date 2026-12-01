// LC 2483 Minimum Penalty for a Shop
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int bestClosingTime(string customers) {
        // Penalty(j) - Penalty(0) changes by -1 for each 'Y' and +1 for each 'N' before j.
        int cur = 0, best = 0, bestJ = 0;
        for (int j = 0; j < (int)customers.size(); j++) {
            cur += (customers[j] == 'Y') ? -1 : 1; // moving closing time past hour j
            if (cur < best) { best = cur; bestJ = j + 1; } // strict < keeps the earliest hour
        }
        return bestJ;
    }
};
// ---- tests ----
int brute(const string& s) {
    int n = s.size(), bp = INT_MAX, bj = 0;
    for (int j = 0; j <= n; j++) {
        int p = 0; for (int i = 0; i < n; i++) p += (i < j) ? (s[i] == 'N') : (s[i] == 'Y');
        if (p < bp) { bp = p; bj = j; }
    }
    return bj;
}
int main() {
    bool ok = true;
    if (Solution().bestClosingTime("YYNY") != 2) { ok = false; cout << "FAIL 2483 ex1\n"; }
    if (Solution().bestClosingTime("NNNNN") != 0) { ok = false; cout << "FAIL 2483 ex2\n"; }
    if (Solution().bestClosingTime("YYYY") != 4) { ok = false; cout << "FAIL 2483 ex3\n"; }
    mt19937 rng(9);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 10 + 1; string s; for (int i = 0; i < n; i++) s += "YN"[rng() % 2];
        if (Solution().bestClosingTime(s) != brute(s)) { ok = false; cout << "FAIL 2483 brute " << s << "\n"; break; }
    }
    if (ok) cout << "OK 2483\n";
}
