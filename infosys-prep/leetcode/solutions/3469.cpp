// LC 3469 Find Minimum Cost to Remove Array Elements
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minCost(vector<int>& nums) {
        int n = nums.size();
        // The array always looks like [nums[j]] + nums[i..], with one leftover element j < i.
        // dp[j][i] = min cost to clear that state. i only takes values 1, 3, 5, ...
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
        for (int i = (n % 2 == 1 ? n : n - 1); i >= 1; i -= 2) {       // largest odd i <= n first
            for (int j = 0; j < i; j++) {
                if (i == n) { dp[j][i] = nums[j]; continue; }                       // only nums[j] left
                if (i == n - 1) { dp[j][i] = max(nums[j], nums[i]); continue; }     // two left: remove both
                int a = nums[j], b = nums[i], c = nums[i + 1];                      // first three elements
                dp[j][i] = min({max(b, c) + dp[j][i + 2],        // remove b, c; keep a
                                max(a, c) + dp[i][i + 2],        // remove a, c; keep b
                                max(a, b) + dp[i + 1][i + 2]});  // remove a, b; keep c
            }
        }
        return dp[0][1];
    }
};
// ---- tests ----
int brute(vector<int> a) {
    if (a.size() < 3) return a.empty() ? 0 : *max_element(a.begin(), a.end());
    int best = INT_MAX;
    for (int x = 0; x < 3; x++) for (int y = x + 1; y < 3; y++) {
        vector<int> b; for (int k = 0; k < (int)a.size(); k++) if (k != x && k != y) b.push_back(a[k]);
        best = min(best, max(a[x], a[y]) + brute(b));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{6,2,8,4}; ok &= Solution().minCost(a) == 12; }
    { vector<int> a{2,1,3,3}; ok &= Solution().minCost(a) == 5; }
    mt19937 rng(37);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 9; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 10;
        if (Solution().minCost(a) != brute(a)) { ok = false; for (int x : a) cout << x << " "; cout << "\n"; }
    }
    { vector<int> a(1000, 1000000); ok &= Solution().minCost(a) == 500 * 1000000; }   // max size
    cout << (ok ? "OK 3469" : "FAIL 3469") << "\n";
}
