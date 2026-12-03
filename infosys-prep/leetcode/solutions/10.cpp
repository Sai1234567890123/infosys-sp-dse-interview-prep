// LC 10 Regular Expression Matching
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isMatch(string s, string p) {
        int n = s.size(), m = p.size();
        // dp[i][j] = s[i..] matches p[j..]
        vector<vector<char>> dp(n + 1, vector<char>(m + 1, 0));
        dp[n][m] = 1;
        for (int i = n; i >= 0; i--)
            for (int j = m - 1; j >= 0; j--) {
                bool first = i < n && (p[j] == s[i] || p[j] == '.');   // current chars match
                if (j + 1 < m && p[j + 1] == '*')
                    dp[i][j] = dp[i][j + 2]                  // use "x*" zero times
                            || (first && dp[i + 1][j]);      // or eat s[i] and keep "x*"
                else
                    dp[i][j] = first && dp[i + 1][j + 1];
            }
        return dp[0][0];
    }
};
// ---- tests ----
bool brute(const string& s, const string& p) {   // plain recursion
    if (p.empty()) return s.empty();
    bool first = !s.empty() && (p[0] == s[0] || p[0] == '.');
    if (p.size() >= 2 && p[1] == '*') return brute(s, p.substr(2)) || (first && brute(s.substr(1), p));
    return first && brute(s.substr(1), p.substr(1));
}
int main() {
    bool ok = true;
    ok &= Solution().isMatch("aa", "a") == false;
    ok &= Solution().isMatch("aa", "a*") == true;
    ok &= Solution().isMatch("ab", ".*") == true;
    ok &= Solution().isMatch("mississippi", "mis*is*p*.") == false;
    ok &= Solution().isMatch("aab", "c*a*b") == true;
    if (!ok) { cout << "FAIL 10 examples\n"; return 0; }
    mt19937 rng(79);
    for (int it = 0; it < 1000; it++) {
        int n = rng() % 7, m = 1 + rng() % 7; string s, p;
        for (int i = 0; i < n; i++) s += char('a' + rng() % 2);
        for (int i = 0; i < m; i++) {
            int r = rng() % 4;
            if (r == 3 && !p.empty() && p.back() != '*') p += '*';
            else if (r == 2) p += '.';
            else p += char('a' + rng() % 2);
        }
        if (Solution().isMatch(s, p) != brute(s, p)) { cout << "FAIL 10 brute " << s << " " << p << "\n"; return 0; }
    }
    cout << "OK 10\n";
}
