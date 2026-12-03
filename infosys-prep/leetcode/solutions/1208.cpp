// LC 1208 Get Equal Substrings Within Budget
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int equalSubstring(string s, string t, int maxCost) {
        int l = 0, cost = 0, best = 0;
        for (int r = 0; r < (int)s.size(); r++) {
            cost += abs(s[r] - t[r]);                 // extend the window to the right
            while (cost > maxCost) {                  // too expensive: shrink from the left
                cost -= abs(s[l] - t[l]);
                l++;
            }
            best = max(best, r - l + 1);              // window [l, r] is within budget
        }
        return best;
    }
};
// ---- tests ----
int brute(const string& s, const string& t, int mc) {
    int n = s.size(), best = 0;
    for (int i = 0; i < n; i++) { int c = 0; for (int j = i; j < n; j++) { c += abs(s[j] - t[j]); if (c <= mc) best = max(best, j - i + 1); } }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().equalSubstring("abcd", "bcdf", 3) == 3;
    ok &= Solution().equalSubstring("abcd", "cdef", 3) == 1;
    ok &= Solution().equalSubstring("abcd", "acde", 0) == 1;
    mt19937 rng(2);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; string s, t;
        for (int i = 0; i < n; i++) { s += char('a' + rng() % 6); t += char('a' + rng() % 6); }
        int mc = rng() % 15;
        if (Solution().equalSubstring(s, t, mc) != brute(s, t, mc)) ok = false;
    }
    cout << (ok ? "OK 1208" : "FAIL 1208") << "\n";
}
