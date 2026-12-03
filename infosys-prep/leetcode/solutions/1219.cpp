// LC 1219 Path with Maximum Gold
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int m, n;
    // best gold from a path starting at (i,j); cells on the current path are temporarily set to 0
    int dfs(vector<vector<int>>& g, int i, int j) {
        if (i < 0 || j < 0 || i >= m || j >= n || g[i][j] == 0) return 0;
        int val = g[i][j];
        g[i][j] = 0;                                   // mark visited
        int best = 0;
        best = max(best, dfs(g, i + 1, j));
        best = max(best, dfs(g, i - 1, j));
        best = max(best, dfs(g, i, j + 1));
        best = max(best, dfs(g, i, j - 1));
        g[i][j] = val;                                 // backtrack: restore the cell
        return val + best;
    }
public:
    int getMaximumGold(vector<vector<int>>& grid) {
        m = grid.size(); n = grid[0].size();
        int ans = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (grid[i][j]) ans = max(ans, dfs(grid, i, j));   // try every gold cell as a start
        return ans;
    }
};
// ---- tests ----
// brute: bitmask DP over simple paths among gold cells
int brute(vector<vector<int>> g) {
    int m = g.size(), n = g[0].size();
    vector<pair<int,int>> c;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (g[i][j]) c.push_back({i, j});
    int k = c.size(), best = 0;
    vector<vector<char>> can(1 << k, vector<char>(k, 0));
    for (int v = 0; v < k; v++) can[1 << v][v] = 1;
    for (int mask = 1; mask < (1 << k); mask++)
        for (int v = 0; v < k; v++) if (can[mask][v]) {
            int s = 0; for (int t = 0; t < k; t++) if (mask >> t & 1) s += g[c[t].first][c[t].second];
            best = max(best, s);
            for (int u = 0; u < k; u++) if (!(mask >> u & 1) && abs(c[u].first - c[v].first) + abs(c[u].second - c[v].second) == 1)
                can[mask | 1 << u][u] = 1;
        }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{0,6,0},{5,8,7},{0,9,0}}; int r = Solution().getMaximumGold(g); if (r != 24) { ok = false; cout << "ex1 " << r << "\n"; } }
    { vector<vector<int>> g{{1,0,7},{2,0,6},{3,4,5},{0,3,0},{9,0,20}}; int r = Solution().getMaximumGold(g); if (r != 28) { ok = false; cout << "ex2 " << r << "\n"; } }
    mt19937 rng(3);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 4, n = 1 + rng() % 4;
        vector<vector<int>> g(m, vector<int>(n));
        int cntg = 0;
        for (auto &row : g) for (auto &x : row) { x = (rng() % 4 && cntg < 12) ? 1 + rng() % 100 : 0; if (x) cntg++; }
        int e = brute(g), r = Solution().getMaximumGold(g);
        if (e != r) { ok = false; cout << "mismatch " << r << " " << e << "\n"; }
    }
    cout << (ok ? "OK 1219" : "FAIL 1219") << "\n";
}
