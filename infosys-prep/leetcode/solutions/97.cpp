// LC 97 Interleaving String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isInterleave(string s1, string s2, string s3) {
        int n = s1.size(), m = s2.size();
        if (n + m != (int)s3.size()) return false;
        // dp[j]: can s1[0..i) and s2[0..j) form s3[0..i+j)  (row i kept in one array)
        vector<bool> dp(m + 1, false);
        for (int i = 0; i <= n; i++) {
            for (int j = 0; j <= m; j++) {
                if (i == 0 && j == 0) { dp[0] = true; continue; }
                bool fromS1 = i > 0 && dp[j] && s1[i - 1] == s3[i + j - 1];        // dp[j] still holds row i-1
                bool fromS2 = j > 0 && dp[j - 1] && s2[j - 1] == s3[i + j - 1];    // dp[j-1] already row i
                dp[j] = fromS1 || fromS2;
            }
        }
        return dp[m];
    }
};
// ---- tests ----
bool brute(const string& a, const string& b, const string& c, int i = 0, int j = 0) {
    if (i + j == (int)c.size()) return i == (int)a.size() && j == (int)b.size();
    if (i < (int)a.size() && a[i] == c[i + j] && brute(a, b, c, i + 1, j)) return true;
    if (j < (int)b.size() && b[j] == c[i + j] && brute(a, b, c, i, j + 1)) return true;
    return false;
}
int main() {
    bool ok = true;
    ok &= Solution().isInterleave("aabcc", "dbbca", "aadbbcbcac") == true;
    ok &= Solution().isInterleave("aabcc", "dbbca", "aadbbbaccc") == false;
    ok &= Solution().isInterleave("", "", "") == true;
    ok &= Solution().isInterleave("a", "", "c") == false;
    mt19937 rng(34);
    for (int it = 0; it < 800 && ok; it++) {
        int n = rng() % 5, m = rng() % 5; string a(n, 'a'), b(m, 'a');
        for (auto& c : a) c = 'a' + rng() % 2;
        for (auto& c : b) c = 'a' + rng() % 2;
        string c;
        if (rng() % 2) { int i = 0, j = 0; while (i < n || j < m) { if (j == m || (i < n && rng() % 2)) c += a[i++]; else c += b[j++]; } }
        else { int L = rng() % 9; c = string(L, 'a'); for (auto& x : c) x = 'a' + rng() % 2; }
        if (Solution().isInterleave(a, b, c) != brute(a, b, c)) ok = false;
    }
    cout << (ok ? "OK 97" : "FAIL 97") << "\n";
}
