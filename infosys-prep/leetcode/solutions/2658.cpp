// LC 2658 Maximum Number of Fish in a Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int m, n;
    // collect all fish in the water component containing (r, c), zeroing cells as visited
    int dfs(vector<vector<int>>& g, int r, int c) {
        if (r < 0 || r >= m || c < 0 || c >= n || g[r][c] == 0) return 0;
        int fish = g[r][c];
        g[r][c] = 0;
        return fish + dfs(g, r + 1, c) + dfs(g, r - 1, c) + dfs(g, r, c + 1) + dfs(g, r, c - 1);
    }
public:
    int findMaxFish(vector<vector<int>>& grid) {
        m = grid.size(); n = grid[0].size();
        int best = 0;
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++)
                if (grid[r][c] > 0) best = max(best, dfs(grid, r, c));
        return best;
    }
};
// ---- tests ----
int brute(vector<vector<int>> g) {
    int m = g.size(), n = g[0].size();
    vector<int> p(m * n); iota(p.begin(), p.end(), 0);
    function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (g[i][j]) {
        if (i + 1 < m && g[i+1][j]) p[f(i*n+j)] = f((i+1)*n+j);
        if (j + 1 < n && g[i][j+1]) p[f(i*n+j)] = f(i*n+j+1);
    }
    map<int,int> s; int best = 0;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (g[i][j]) best = max(best, s[f(i*n+j)] += g[i][j]);
    return best;
}
int main() {
    bool ok = true;
    {
        vector<vector<int>> g = {{0,2,1,0},{4,0,0,3},{1,0,0,4},{0,3,2,0}};
        int got = Solution().findMaxFish(g);
        if (got != 7) { ok = false; cout << "FAIL 2658 ex1 got " << got << "\n"; }
    }
    {
        vector<vector<int>> g = {{1,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,1}};
        int got = Solution().findMaxFish(g);
        if (got != 1) { ok = false; cout << "FAIL 2658 ex2 got " << got << "\n"; }
    }
    mt19937 rng(2658);
    for (int t = 0; t < 400 && ok; t++) {
        int m = rng() % 6 + 1, n = rng() % 6 + 1; vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (auto& x : r) x = (rng() % 2) ? rng() % 11 : 0;
        int b = brute(g), a = Solution().findMaxFish(g);
        if (a != b) { ok = false; cout << "FAIL 2658 random got " << a << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 2658\n";
}
