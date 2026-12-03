// LC 1799 Maximize Score After N Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxScore(vector<int>& nums) {
        int m = nums.size();                          // m = 2n <= 14
        vector<vector<int>> g(m, vector<int>(m));
        for (int i = 0; i < m; i++)
            for (int j = i + 1; j < m; j++) g[i][j] = __gcd(nums[i], nums[j]);
        // dp[mask] = best score after removing exactly the elements in mask (in pairs);
        // the next operation number is popcount(mask)/2 + 1
        vector<int> dp(1 << m, -1);
        dp[0] = 0;
        for (int mask = 0; mask < (1 << m); mask++) {
            if (dp[mask] < 0) continue;               // unreachable (odd popcount)
            int op = __builtin_popcount(mask) / 2 + 1;
            // any free pair may be taken next (the order matters, since op multiplies the gcd)
            for (int i = 0; i < m; i++) {
                if (mask >> i & 1) continue;
                for (int j = i + 1; j < m; j++) {
                    if (mask >> j & 1) continue;
                    int nm = mask | (1 << i) | (1 << j);
                    dp[nm] = max(dp[nm], dp[mask] + op * g[i][j]);
                }
            }
        }
        return dp[(1 << m) - 1];
    }
};
// ---- tests ----
// brute: try every perfect matching; for a fixed matching the best order gives the largest gcd the largest multiplier
int bestMatch(vector<int>& a, vector<int>& used, vector<int>& gs) {
    int m = a.size(), i = 0; while (i < m && used[i]) i++;
    if (i == m) { vector<int> s = gs; sort(s.begin(), s.end()); int r = 0; for (size_t k = 0; k < s.size(); k++) r += (k + 1) * s[k]; return r; }
    int best = 0; used[i] = 1;
    for (int j = i + 1; j < m; j++) if (!used[j]) { used[j] = 1; gs.push_back(__gcd(a[i], a[j])); best = max(best, bestMatch(a, used, gs)); gs.pop_back(); used[j] = 0; }
    used[i] = 0; return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2}; ok &= Solution().maxScore(a) == 1; }
    { vector<int> a{3,4,6,8}; ok &= Solution().maxScore(a) == 11; }
    { vector<int> a{1,2,3,4,5,6}; ok &= Solution().maxScore(a) == 14; }
    mt19937 rng(139);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 5; vector<int> a(2 * n); for (auto& x : a) x = 1 + rng() % 60;
        vector<int> used(2 * n, 0), gs;
        if (Solution().maxScore(a) != bestMatch(a, used, gs)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1799" : "FAIL 1799") << "\n";
}
