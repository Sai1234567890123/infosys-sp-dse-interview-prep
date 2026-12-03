// LC 44 Wildcard Matching
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isMatch(string s, string p) {
        int n = s.size(), m = p.size();
        // dp[j] = does s[0..i-1] match p[0..j-1]; rolled over i
        vector<char> dp(m + 1, 0), prev(m + 1, 0);
        prev[0] = 1;
        for (int j = 1; j <= m; j++) prev[j] = prev[j - 1] && p[j - 1] == '*';   // empty s vs leading stars
        for (int i = 1; i <= n; i++) {
            dp[0] = 0;
            for (int j = 1; j <= m; j++) {
                if (p[j - 1] == '*')
                    dp[j] = dp[j - 1] || prev[j];     // '*' matches empty, or eats s[i-1] and stays
                else
                    dp[j] = prev[j - 1] && (p[j - 1] == '?' || p[j - 1] == s[i - 1]);
            }
            swap(dp, prev);
        }
        return prev[m];
    }
};
// ---- tests ----
bool brute(const string& s, const string& p, size_t i = 0, size_t j = 0) {
    if (j == p.size()) return i == s.size();
    if (p[j] == '*') { for (size_t t = i; t <= s.size(); t++) if (brute(s, p, t, j + 1)) return true; return false; }
    return i < s.size() && (p[j] == '?' || p[j] == s[i]) && brute(s, p, i + 1, j + 1);
}
int main() {
    bool ok = true;
    ok &= Solution().isMatch("aa", "a") == false;
    ok &= Solution().isMatch("aa", "*") == true;
    ok &= Solution().isMatch("cb", "?a") == false;
    ok &= Solution().isMatch("", "") == true && Solution().isMatch("", "**") == true && Solution().isMatch("adceb", "*a*b") == true;
    mt19937 rng(37);
    const string pc = "ab?*";
    for (int it = 0; it < 2000 && ok; it++) {
        int n = rng() % 8, m = rng() % 7; string s(n, 'a'), p(m, 'a');
        for (auto& c : s) c = 'a' + rng() % 2;
        for (auto& c : p) c = pc[rng() % 4];
        if (Solution().isMatch(s, p) != brute(s, p)) { ok = false; cout << "mismatch " << s << " " << p << "\n"; }
    }
    cout << (ok ? "OK 44" : "FAIL 44") << "\n";
}
