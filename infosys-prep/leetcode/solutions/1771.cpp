// LC 1771 Maximize Palindrome Length From Subsequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestPalindrome(string word1, string word2) {
        string s = word1 + word2;
        int n = s.size(), n1 = word1.size(), ans = 0;
        // dp[i][j] = longest palindromic subsequence of s[i..j]
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int i = n - 1; i >= 0; i--) {
            dp[i][i] = 1;
            for (int j = i + 1; j < n; j++) {
                if (s[i] == s[j]) {
                    dp[i][j] = dp[i + 1][j - 1] + 2;
                    // the outermost pair uses one char from each word -> both parts non-empty
                    if (i < n1 && j >= n1) ans = max(ans, dp[i][j]);
                } else dp[i][j] = max(dp[i + 1][j], dp[i][j - 1]);
            }
        }
        return ans;
    }
};
// ---- tests ----
int brute(const string &a, const string &b) {
    int best = 0, n = a.size(), m = b.size();
    for (int x = 1; x < (1 << n); x++) for (int y = 1; y < (1 << m); y++) {
        string t; for (int i = 0; i < n; i++) if (x >> i & 1) t += a[i];
        for (int i = 0; i < m; i++) if (y >> i & 1) t += b[i];
        string r(t.rbegin(), t.rend()); if (t == r) best = max(best, (int)t.size());
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().longestPalindrome("cacb", "cbba") == 5;
    ok &= Solution().longestPalindrome("ab", "ab") == 3;
    ok &= Solution().longestPalindrome("aa", "bb") == 0;
    mt19937 rng(1771);
    for (int it = 0; it < 300 && ok; it++) {
        string a, b; int n = 1 + rng() % 6, m = 1 + rng() % 6;
        for (int i = 0; i < n; i++) a += char('a' + rng() % 3);
        for (int i = 0; i < m; i++) b += char('a' + rng() % 3);
        if (Solution().longestPalindrome(a, b) != brute(a, b)) { ok = false; cout << "FAIL 1771 brute " << a << " " << b << "\n"; }
    }
    cout << (ok ? "OK 1771" : "FAIL 1771") << "\n";
}
