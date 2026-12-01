// LC 2370 Longest Ideal Subsequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestIdealString(string s, int k) {
        int dp[26] = {0};                  // dp[c] = longest ideal subsequence so far ending with letter c
        for (char ch : s) {
            int c = ch - 'a', best = 0;
            for (int d = max(0, c - k); d <= min(25, c + k); d++) best = max(best, dp[d]);
            dp[c] = best + 1;              // append ch to the best compatible ending
        }
        return *max_element(dp, dp + 26);
    }
};
// ---- tests ----
int brute(const string &s, int k) {
    int n = s.size(), best = 0;
    for (int m = 1; m < (1 << n); m++) {
        int last = -1, len = 0; bool good = true;
        for (int i = 0; i < n; i++) if (m >> i & 1) {
            if (last >= 0 && abs(s[i] - s[last]) > k) { good = false; break; }
            last = i; len++;
        }
        if (good) best = max(best, len);
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().longestIdealString("acfgbd", 2) == 4;
    ok &= Solution().longestIdealString("abcd", 3) == 4;
    mt19937 rng(2370);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 8);
        int k = rng() % 5;
        if (Solution().longestIdealString(s, k) != brute(s, k)) { ok = false; cout << "FAIL 2370 brute " << s << " " << k << "\n"; }
    }
    cout << (ok ? "OK 2370" : "FAIL 2370") << "\n";
}
