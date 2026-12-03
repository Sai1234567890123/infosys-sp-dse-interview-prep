// LC 1143 Longest Common Subsequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        int n = text1.size(), m = text2.size();
        // dp[i][j] = LCS of text1[0..i) and text2[0..j)
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++)
                if (text1[i-1] == text2[j-1]) dp[i][j] = dp[i-1][j-1] + 1;   // use both chars
                else dp[i][j] = max(dp[i-1][j], dp[i][j-1]);                 // drop one of them
        return dp[n][m];
    }
};
// ---- tests ----
int brute(const string& a, const string& b) {
    int n = a.size(), best = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        string s; for (int i = 0; i < n; i++) if (mask >> i & 1) s += a[i];
        size_t p = 0; for (char c : b) if (p < s.size() && s[p] == c) p++;
        if (p == s.size()) best = max(best, (int)s.size());
    }
    return best;
}
int main() {
    bool ok = true;
    vector<tuple<string,string,int>> ex = {{"abcde","ace",3},{"abc","abc",3},{"abc","def",0}};
    for (auto& [a, b, e] : ex) if (Solution().longestCommonSubsequence(a, b) != e) { ok = false; printf("FAIL 1143 example\n"); }
    mt19937 rng(17);
    for (int it = 0; it < 300; it++) {
        string a(rng()%10+1, 'a'), b(rng()%10+1, 'a'); for (auto& c : a) c = 'a'+rng()%3; for (auto& c : b) c = 'a'+rng()%3;
        if (Solution().longestCommonSubsequence(a, b) != brute(a, b)) { ok = false; printf("FAIL 1143 brute\n"); break; }
    }
    if (ok) printf("OK 1143\n");
}
