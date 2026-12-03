// LC 3567 Minimum Absolute Difference in Sliding Submatrix
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> minAbsDiff(vector<vector<int>>& grid, int k) {
        int m = grid.size(), n = grid[0].size();
        vector<vector<int>> ans(m - k + 1, vector<int>(n - k + 1, 0));
        vector<int> vals;
        for (int i = 0; i + k <= m; i++)
            for (int j = 0; j + k <= n; j++) {
                vals.clear();
                for (int r = i; r < i + k; r++)
                    for (int c = j; c < j + k; c++) vals.push_back(grid[r][c]);
                sort(vals.begin(), vals.end());   // closest distinct values are neighbours after sorting
                int best = INT_MAX;
                for (int t = 1; t < (int)vals.size(); t++)
                    if (vals[t] != vals[t - 1]) best = min(best, vals[t] - vals[t - 1]);   // skip equal values
                ans[i][j] = best == INT_MAX ? 0 : best;   // all values equal -> 0
            }
        return ans;
    }
};
// ---- tests ----
vector<vector<int>> brute(const vector<vector<int>>& g, int k) {
    int m = g.size(), n = g[0].size(); vector<vector<int>> a(m - k + 1, vector<int>(n - k + 1));
    for (int i = 0; i + k <= m; i++) for (int j = 0; j + k <= n; j++) {
        int best = INT_MAX;
        for (int p = 0; p < k * k; p++) for (int q = 0; q < k * k; q++) {
            int x = g[i + p / k][j + p % k], y = g[i + q / k][j + q % k];
            if (x != y) best = min(best, abs(x - y));
        }
        a[i][j] = best == INT_MAX ? 0 : best;
    }
    return a;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{1,8},{3,-2}}; ok &= Solution().minAbsDiff(g, 2) == vector<vector<int>>{{2}}; }
    { vector<vector<int>> g{{3,-1}}; ok &= Solution().minAbsDiff(g, 1) == vector<vector<int>>{{0,0}}; }
    { vector<vector<int>> g{{1,-2,3},{2,3,5}}; ok &= Solution().minAbsDiff(g, 2) == vector<vector<int>>{{1,2}}; }
    mt19937 rng(21);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5, k = 1 + rng() % min(m, n);
        vector<vector<int>> g(m, vector<int>(n)); for (auto& r : g) for (auto& x : r) x = (int)(rng() % 21) - 10;
        if (Solution().minAbsDiff(g, k) != brute(g, k)) ok = false;
    }
    cout << (ok ? "OK 3567" : "FAIL 3567") << "\n";
}
