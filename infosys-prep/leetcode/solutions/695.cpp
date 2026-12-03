// LC 695 Max Area of Island
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int m, n;
    int dfs(vector<vector<int>>& g, int r, int c) {   // returns size of the island through (r,c)
        if (r < 0 || c < 0 || r >= m || c >= n || g[r][c] == 0) return 0;
        g[r][c] = 0;                                   // mark visited by sinking the cell
        return 1 + dfs(g, r + 1, c) + dfs(g, r - 1, c) + dfs(g, r, c + 1) + dfs(g, r, c - 1);
    }
public:
    int maxAreaOfIsland(vector<vector<int>>& grid) {
        m = grid.size(); n = grid[0].size();
        int best = 0;
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++)
            if (grid[i][j] == 1) best = max(best, dfs(grid, i, j));
        return best;
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& g) {             // DSU sizes
    int m = g.size(), n = g[0].size(); vector<int> p(m * n); iota(p.begin(), p.end(), 0);
    function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (g[i][j]) {
        if (i + 1 < m && g[i+1][j]) p[f(i*n+j)] = f((i+1)*n+j);
        if (j + 1 < n && g[i][j+1]) p[f(i*n+j)] = f(i*n+j+1);
    }
    map<int,int> sz; int best = 0;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (g[i][j]) best = max(best, ++sz[f(i*n+j)]);
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{0,0,1,0,0,0,0,1,0,0,0,0,0},{0,0,0,0,0,0,0,1,1,1,0,0,0},{0,1,1,0,1,0,0,0,0,0,0,0,0},{0,1,0,0,1,1,0,0,1,0,1,0,0},{0,1,0,0,1,1,0,0,1,1,1,0,0},{0,0,0,0,0,0,0,0,0,0,1,0,0},{0,0,0,0,0,0,0,1,1,1,0,0,0},{0,0,0,0,0,0,0,1,1,0,0,0,0}};
      ok &= Solution().maxAreaOfIsland(g) == 6; }
    { vector<vector<int>> g{{0,0,0,0,0,0,0,0}}; ok &= Solution().maxAreaOfIsland(g) == 0; }
    mt19937 rng(83);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 7, n = 1 + rng() % 7; vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (auto& v : r) v = rng() % 2;
        int e = brute(g);
        if (Solution().maxAreaOfIsland(g) != e) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 695" : "FAIL 695") << "\n";
}
