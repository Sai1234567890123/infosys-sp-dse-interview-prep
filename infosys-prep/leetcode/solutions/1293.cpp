// LC 1293 Shortest Path in a Grid with Obstacles Elimination
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int shortestPath(vector<vector<int>>& grid, int k) {
        int m = grid.size(), n = grid[0].size();
        if (k >= m + n - 2) return m + n - 2;          // enough removals to walk the Manhattan path directly
        // best[r][c] = most removals left when reaching (r,c); a state with fewer left is never useful
        vector<vector<int>> best(m, vector<int>(n, -1));
        queue<array<int,3>> q;                          // (row, col, removals left), BFS by layers = steps
        q.push({0, 0, k}); best[0][0] = k;
        int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        for (int steps = 0; !q.empty(); steps++) {
            for (int sz = q.size(); sz > 0; sz--) {
                auto [r, c, left] = q.front(); q.pop();
                if (r == m - 1 && c == n - 1) return steps;
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr < 0 || nc < 0 || nr >= m || nc >= n) continue;
                    int nl = left - grid[nr][nc];          // stepping on an obstacle uses one removal
                    if (nl < 0 || nl <= best[nr][nc]) continue;
                    best[nr][nc] = nl;
                    q.push({nr, nc, nl});
                }
            }
        }
        return -1;
    }
};
// ---- tests ----
int bfsPlain(vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size(); vector<vector<int>> d(m, vector<int>(n, -1)); queue<pair<int,int>> q; q.push({0,0}); d[0][0] = 0;
    int dr[] = {1,-1,0,0}, dc[] = {0,0,1,-1};
    while (!q.empty()) { auto [r, c] = q.front(); q.pop();
        for (int e = 0; e < 4; e++) { int a = r + dr[e], b = c + dc[e];
            if (a >= 0 && b >= 0 && a < m && b < n && !g[a][b] && d[a][b] < 0) { d[a][b] = d[r][c] + 1; q.push({a, b}); } } }
    return d[m-1][n-1];
}
int brute(vector<vector<int>> g, int k) { // remove every subset of <= k obstacles and BFS
    int m = g.size(), n = g[0].size(); vector<pair<int,int>> obs;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (g[i][j]) obs.push_back({i, j});
    int best = -1;
    for (int s = 0; s < (1 << obs.size()); s++) { if (__builtin_popcount(s) > k) continue;
        auto h = g; for (size_t i = 0; i < obs.size(); i++) if (s >> i & 1) h[obs[i].first][obs[i].second] = 0;
        int d = bfsPlain(h); if (d >= 0 && (best < 0 || d < best)) best = d; }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> g1 = {{0,0,0},{1,1,0},{0,0,0},{0,1,1},{0,0,0}}, g2 = {{0,1,1},{1,1,1},{1,0,0}};
    if (Solution().shortestPath(g1, 1) != 6) { ok = false; cout << "FAIL 1293 ex1\n"; }
    if (Solution().shortestPath(g2, 1) != -1) { ok = false; cout << "FAIL 1293 ex2\n"; }
    mt19937 rng(12);
    for (int t = 0; t < 300 && ok; t++) {
        int m = rng() % 4 + 1, n = rng() % 4 + 1; vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (auto& x : r) x = rng() % 100 < 40;
        g[0][0] = g[m-1][n-1] = 0; int cnt = 0; for (auto& r : g) for (int x : r) cnt += x;
        if (cnt > 10) continue;
        int k = rng() % 4 + 1;
        if (Solution().shortestPath(g, k) != brute(g, k)) { ok = false; cout << "FAIL 1293 brute\n"; }
    }
    if (ok) cout << "OK 1293\n";
}
