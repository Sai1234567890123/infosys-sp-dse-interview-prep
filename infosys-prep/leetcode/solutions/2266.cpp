// LC 2266 Count Number of Texts
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countTexts(string pressedKeys) {
        const int MOD = 1e9 + 7;
        int n = pressedKeys.size();
        vector<long long> dp(n + 1, 0);             // dp[i] = number of texts for the first i presses
        dp[0] = 1;
        for (int i = 1; i <= n; i++) {
            char c = pressedKeys[i - 1];
            int maxLen = (c == '7' || c == '9') ? 4 : 3;   // 7 and 9 have 4 letters
            // the last letter used len presses of the same key
            for (int len = 1; len <= maxLen && i - len >= 0 && pressedKeys[i - len] == c; len++)
                dp[i] = (dp[i] + dp[i - len]) % MOD;
        }
        return (int)dp[n];
    }
};
// ---- tests ----
long long brute(const string& s, size_t i) { // plain recursion, small strings
    if (i == s.size()) return 1;
    int mx = (s[i] == '7' || s[i] == '9') ? 4 : 3; long long r = 0;
    for (int len = 1; len <= mx && i + len <= s.size() && s[i + len - 1] == s[i]; len++) r += brute(s, i + len);
    return r;
}
int main() {
    bool ok = true;
    if (Solution().countTexts("22233") != 8) { ok = false; cout << "FAIL 2266 ex1\n"; }
    if (Solution().countTexts("222222222222222222222222222222222222") != 82876089) { ok = false; cout << "FAIL 2266 ex2\n"; }
    mt19937 rng(28);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 14 + 1; string s; for (int i = 0; i < n; i++) s += "2779"[rng() % 4];
        if (Solution().countTexts(s) != brute(s, 0)) { ok = false; cout << "FAIL 2266 brute\n"; }
    }
    if (ok) cout << "OK 2266\n";
}
