// LC 3276 Select Cells in Grid With Maximum Score
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxScore(vector<vector<int>>& grid) {
        int m = grid.size();
        vector<int> rowsOf(101, 0);                   // rowsOf[v] = bitmask of rows that contain value v
        for (int i = 0; i < m; i++)
            for (int x : grid[i]) rowsOf[x] |= 1 << i;
        vector<int> dp(1 << m, -1);                   // dp[mask] = best score using rows in mask
        dp[0] = 0;
        for (int v = 1; v <= 100; v++) {              // each value is used at most once
            if (!rowsOf[v]) continue;
            vector<int> nd = dp;                      // option: skip value v
            for (int mask = 0; mask < (1 << m); mask++) {
                if (dp[mask] < 0) continue;
                for (int r = 0; r < m; r++)           // option: take v from a free row r
                    if ((rowsOf[v] >> r & 1) && !(mask >> r & 1))
                        nd[mask | 1 << r] = max(nd[mask | 1 << r], dp[mask] + v);
            }
            dp = nd;
        }
        return *max_element(dp.begin(), dp.end());
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size(), best = 0;
    vector<int> ch(m, 0);                             // ch[i] = n means no cell from row i
    function<void(int, set<int>&, int)> rec = [&](int i, set<int>& used, int s) {
        if (i == m) { best = max(best, s); return; }
        rec(i + 1, used, s);
        for (int j = 0; j < n; j++) if (!used.count(g[i][j])) { used.insert(g[i][j]); rec(i + 1, used, s + g[i][j]); used.erase(g[i][j]); }
    };
    set<int> u; rec(0, u, 0);
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{1,2,3},{4,3,2},{1,1,1}}; if (Solution().maxScore(g) != 8) ok = false; }
    { vector<vector<int>> g{{8,7,6},{8,3,2}}; if (Solution().maxScore(g) != 15) ok = false; }
    mt19937 rng(13);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 4;
        vector<vector<int>> g(m, vector<int>(n)); for (auto &r : g) for (auto &x : r) x = 1 + rng() % 7;
        if (brute(g) != Solution().maxScore(g)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3276" : "FAIL 3276") << "\n";
}
