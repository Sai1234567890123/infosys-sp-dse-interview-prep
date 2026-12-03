// LC 63 Unique Paths II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
        int m = obstacleGrid.size(), n = obstacleGrid[0].size();
        // unsigned arithmetic wraps instead of overflowing; the final answer fits, so it stays exact
        vector<unsigned long long> dp(n, 0);           // dp[j] = paths to (i, j)
        dp[0] = 1;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                if (obstacleGrid[i][j] == 1) dp[j] = 0;   // nothing passes through an obstacle
                else if (j > 0) dp[j] += dp[j - 1];       // from above (old dp[j]) + from left
            }
        return (int)dp[n - 1];
    }
};
// ---- tests ----
long long brute(vector<vector<int>>& g, int i, int j) {
    int m = g.size(), n = g[0].size();
    if (i >= m || j >= n || g[i][j]) return 0;
    if (i == m - 1 && j == n - 1) return 1;
    return brute(g, i + 1, j) + brute(g, i, j + 1);
}
int main() {
    bool good = true;
    auto check = [&](vector<vector<int>> g, int exp) {
        int got = Solution().uniquePathsWithObstacles(g);
        if (got != exp) { good = false; printf("FAIL 63 got %d exp %d\n", got, exp); }
    };
    check({{0,0,0},{0,1,0},{0,0,0}}, 2);
    check({{0,1},{0,0}}, 1);
    check({{1}}, 0);
    mt19937 rng(48);
    for (int t = 0; t < 400 && good; t++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6;
        vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (auto& x : r) x = rng() % 5 == 0;
        check(g, (int)brute(g, 0, 0));
    }
    if (good) puts("OK 63");
}
