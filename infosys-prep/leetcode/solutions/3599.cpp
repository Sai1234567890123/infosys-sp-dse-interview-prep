// LC 3599 Partition Array to Minimize XOR
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minXor(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> pre(n + 1, 0);                       // pre[i] = XOR of nums[0..i-1]
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] ^ nums[i];
        const int INF = INT_MAX;
        // dp[j][i] = best (smallest max XOR) splitting the first i elements into j parts
        vector<vector<int>> dp(k + 1, vector<int>(n + 1, INF));
        dp[0][0] = 0;
        for (int j = 1; j <= k; j++)
            for (int i = j; i <= n; i++)
                for (int l = j - 1; l < i; l++) {        // last part is nums[l..i-1]
                    if (dp[j - 1][l] == INF) continue;
                    dp[j][i] = min(dp[j][i], max(dp[j - 1][l], pre[i] ^ pre[l]));
                }
        return dp[k][n];
    }
};
// ---- tests ----
int brute(const vector<int>& a, int k) {
    int n = a.size(), best = INT_MAX;
    for (int mask = 0; mask < (1 << (n - 1)); mask++) {
        if (__builtin_popcount(mask) != k - 1) continue;
        int mx = 0, cur = 0;
        for (int i = 0; i < n; i++) { cur ^= a[i]; if (i == n - 1 || (mask >> i & 1)) { mx = max(mx, cur); cur = 0; } }
        best = min(best, mx);
    }
    return best;
}
int main() {
    bool ok = true;
    vector<tuple<vector<int>, int, int>> tests = {{{1,2,3}, 2, 1}, {{2,3,3,2}, 3, 2}, {{1,1,2,3,1}, 2, 0}};
    for (auto& [a, k, exp] : tests) {
        int got = Solution().minXor(a, k);
        if (got != exp) { ok = false; cout << "FAIL 3599 got " << got << " exp " << exp << "\n"; }
    }
    mt19937 rng(3599);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 10 + 1, k = rng() % n + 1; vector<int> a(n); for (auto& x : a) x = rng() % 16 + 1;
        int g = Solution().minXor(a, k), b = brute(a, k);
        if (g != b) { ok = false; cout << "FAIL 3599 random got " << g << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 3599\n";
}
