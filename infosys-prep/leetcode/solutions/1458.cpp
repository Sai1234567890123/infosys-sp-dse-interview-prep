// LC 1458 Max Dot Product of Two Subsequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxDotProduct(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size(), m = nums2.size();
        const int NEG = INT_MIN / 2;
        // dp[i][j] = best dot product of NON-EMPTY subsequences of nums1[0..i) and nums2[0..j)
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, NEG));
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++) {
                int pair = nums1[i - 1] * nums2[j - 1];
                int best = pair + max(0, dp[i - 1][j - 1]);   // pair (i-1, j-1), extend an earlier pick only if it helps
                best = max(best, dp[i - 1][j]);                // skip nums1[i-1]
                best = max(best, dp[i][j - 1]);                // skip nums2[j-1]
                dp[i][j] = best;
            }
        return dp[n][m];
    }
};
// ---- tests ----
int brute(vector<int> a, vector<int> b) {
    int n = a.size(), m = b.size(), best = INT_MIN;
    for (int s = 1; s < (1 << n); s++) for (int t = 1; t < (1 << m); t++) {
        if (__builtin_popcount(s) != __builtin_popcount(t)) continue;
        vector<int> x, y;
        for (int i = 0; i < n; i++) if (s >> i & 1) x.push_back(a[i]);
        for (int j = 0; j < m; j++) if (t >> j & 1) y.push_back(b[j]);
        int d = 0; for (int k = 0; k < (int)x.size(); k++) d += x[k] * y[k];
        best = max(best, d);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{2,1,-2,5}, b{3,0,-6}; ok &= Solution().maxDotProduct(a, b) == 18; }
    { vector<int> a{3,-2}, b{2,-6,7}; ok &= Solution().maxDotProduct(a, b) == 21; }
    { vector<int> a{-1,-1}, b{1,1}; ok &= Solution().maxDotProduct(a, b) == -1; }
    mt19937 rng(1458);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 6, m = 1 + rng() % 6; vector<int> a(n), b(m);
        for (auto &x : a) x = (int)(rng() % 21) - 10;
        for (auto &x : b) x = (int)(rng() % 21) - 10;
        if (Solution().maxDotProduct(a, b) != brute(a, b)) { ok = false; cout << "FAIL 1458 brute\n"; }
    }
    cout << (ok ? "OK 1458" : "FAIL 1458") << "\n";
}
