// LC 712 Minimum ASCII Delete Sum for Two Strings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumDeleteSum(string s1, string s2) {
        int n = s1.size(), m = s2.size();
        // dp[i][j]: min delete cost to make s1[0..i) and s2[0..j) equal
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
        for (int i = 1; i <= n; i++) dp[i][0] = dp[i - 1][0] + s1[i - 1];   // delete all of s1's prefix
        for (int j = 1; j <= m; j++) dp[0][j] = dp[0][j - 1] + s2[j - 1];
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++) {
                if (s1[i - 1] == s2[j - 1]) dp[i][j] = dp[i - 1][j - 1];    // keep both equal chars
                else dp[i][j] = min(dp[i - 1][j] + s1[i - 1],               // delete s1's last char
                                    dp[i][j - 1] + s2[j - 1]);              // or s2's last char
            }
        return dp[n][m];
    }
};
// ---- tests ----
int brute(const string& a, const string& b, int i = 0, int j = 0) {
    if (i == (int)a.size()) { int s = 0; for (int k = j; k < (int)b.size(); k++) s += b[k]; return s; }
    if (j == (int)b.size()) { int s = 0; for (int k = i; k < (int)a.size(); k++) s += a[k]; return s; }
    int r = min(a[i] + brute(a, b, i + 1, j), b[j] + brute(a, b, i, j + 1));
    if (a[i] == b[j]) r = min(r, brute(a, b, i + 1, j + 1));
    return r;
}
int main() {
    bool ok = true;
    ok &= Solution().minimumDeleteSum("sea", "eat") == 231;
    ok &= Solution().minimumDeleteSum("delete", "leet") == 403;
    mt19937 rng(36);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 6, m = 1 + rng() % 6; string a(n, 'a'), b(m, 'a');
        for (auto& c : a) c = 'a' + rng() % 3;
        for (auto& c : b) c = 'a' + rng() % 3;
        if (Solution().minimumDeleteSum(a, b) != brute(a, b)) ok = false;
    }
    cout << (ok ? "OK 712" : "FAIL 712") << "\n";
}
