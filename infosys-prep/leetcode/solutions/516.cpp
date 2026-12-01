// LC 516 Longest Palindromic Subsequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestPalindromeSubseq(string s) {
        int n = s.size();
        vector<vector<int>> dp(n, vector<int>(n, 0));   // dp[i][j] = answer for s[i..j]
        for (int i = n - 1; i >= 0; i--) {
            dp[i][i] = 1;
            for (int j = i + 1; j < n; j++) {
                if (s[i] == s[j]) dp[i][j] = dp[i + 1][j - 1] + 2;     // both ends join the palindrome
                else dp[i][j] = max(dp[i + 1][j], dp[i][j - 1]);       // drop one end
            }
        }
        return dp[0][n - 1];
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    ok &= sol.longestPalindromeSubseq("bbbab") == 4;
    ok &= sol.longestPalindromeSubseq("cbbd") == 2;
    mt19937 rng(33);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 12 + 1; string s(n, 'a'); for (char& c : s) c = 'a' + rng() % 3;
        int best = 0;
        for (int m = 1; m < (1 << n); m++) {
            string u; for (int i = 0; i < n; i++) if (m >> i & 1) u += s[i];
            string r(u.rbegin(), u.rend()); if (u == r) best = max(best, (int)u.size());
        }
        if (sol.longestPalindromeSubseq(s) != best) ok = false;
    }
    puts(ok ? "OK 516" : "FAIL 516");
}
