// LC 931 Minimum Falling Path Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int n = matrix.size();
        vector<int> dp = matrix[0], nd(n);           // dp[j] = best path sum ending at (row, j)
        for (int i = 1; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int best = dp[j];                    // from directly above
                if (j > 0) best = min(best, dp[j - 1]);      // from up-left
                if (j + 1 < n) best = min(best, dp[j + 1]);  // from up-right
                nd[j] = best + matrix[i][j];
            }
            swap(dp, nd);
        }
        return *min_element(dp.begin(), dp.end());
    }
};
// ---- tests ----
int brute(vector<vector<int>>& a, int i, int j) {
    int n = a.size();
    if (i == n - 1) return a[i][j];
    int best = INT_MAX;
    for (int d = -1; d <= 1; d++) if (j + d >= 0 && j + d < n) best = min(best, brute(a, i + 1, j + d));
    return a[i][j] + best;
}
int main() {
    bool good = true;
    auto check = [&](vector<vector<int>> g, int exp) {
        int got = Solution().minFallingPathSum(g);
        if (got != exp) { good = false; printf("FAIL 931 got %d exp %d\n", got, exp); }
    };
    check({{2,1,3},{6,5,4},{7,8,9}}, 13);
    check({{-19,57},{-40,-5}}, -59);
    mt19937 rng(48);
    for (int t = 0; t < 400 && good; t++) {
        int n = 1 + rng() % 6;
        vector<vector<int>> g(n, vector<int>(n));
        for (auto& r : g) for (auto& x : r) x = (int)(rng() % 201) - 100;
        int exp = INT_MAX;
        for (int j = 0; j < n; j++) exp = min(exp, brute(g, 0, j));
        check(g, exp);
    }
    if (good) puts("OK 931");
}
