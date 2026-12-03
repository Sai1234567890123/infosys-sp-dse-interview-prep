// LC 2304 Minimum Path Cost in a Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minPathCost(vector<vector<int>>& grid, vector<vector<int>>& moveCost) {
        int m = grid.size(), n = grid[0].size();
        vector<int> dp(n), nd(n);                     // dp[j] = cheapest path ending at (row, j)
        for (int j = 0; j < n; j++) dp[j] = grid[0][j];
        for (int i = 1; i < m; i++) {
            for (int j = 0; j < n; j++) {
                nd[j] = INT_MAX;
                for (int k = 0; k < n; k++)           // came from column k of the previous row
                    nd[j] = min(nd[j], dp[k] + moveCost[grid[i - 1][k]][j]);
                nd[j] += grid[i][j];
            }
            swap(dp, nd);
        }
        return *min_element(dp.begin(), dp.end());
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g, vector<vector<int>>& mc, int i, int j) {
    int m = g.size(), n = g[0].size();
    if (i == m - 1) return g[i][j];
    int best = INT_MAX;
    for (int k = 0; k < n; k++) best = min(best, mc[g[i][j]][k] + brute(g, mc, i + 1, k));
    return g[i][j] + best;
}
int main() {
    bool good = true;
    auto check = [&](vector<vector<int>> g, vector<vector<int>> mc, int exp) {
        int got = Solution().minPathCost(g, mc);
        if (got != exp) { good = false; printf("FAIL 2304 got %d exp %d\n", got, exp); }
    };
    check({{5,3},{4,0},{2,1}}, {{9,8},{1,5},{10,12},{18,6},{2,4},{14,3}}, 17);
    check({{5,1,2},{4,0,3}}, {{12,10,15},{20,23,8},{21,7,1},{8,1,13},{9,10,25},{5,3,2}}, 6);
    mt19937 rng(48);
    for (int t = 0; t < 300 && good; t++) {
        int m = 2 + rng() % 3, n = 2 + rng() % 3;
        vector<int> vals(m * n); iota(vals.begin(), vals.end(), 0); shuffle(vals.begin(), vals.end(), rng);
        vector<vector<int>> g(m, vector<int>(n)), mc(m * n, vector<int>(n));
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) g[i][j] = vals[i * n + j];
        for (auto& r : mc) for (auto& x : r) x = 1 + rng() % 100;
        int exp = INT_MAX; for (int j = 0; j < n; j++) exp = min(exp, brute(g, mc, 0, j));
        check(g, mc, exp);
    }
    if (good) puts("OK 2304");
}
