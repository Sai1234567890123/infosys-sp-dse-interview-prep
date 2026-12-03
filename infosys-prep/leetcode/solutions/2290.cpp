// LC 2290 Minimum Obstacle Removal to Reach Corner
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumObstacles(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<vector<int>> dist(m, vector<int>(n, INT_MAX));
        deque<pair<int,int>> dq;                    // 0-1 BFS: entering an obstacle costs 1, an empty cell 0
        dist[0][0] = 0; dq.push_back({0, 0});
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        while (!dq.empty()) {
            auto [r, c] = dq.front(); dq.pop_front();
            if (r == m - 1 && c == n - 1) return dist[r][c];
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nc < 0 || nr >= m || nc >= n) continue;
                int nd = dist[r][c] + grid[nr][nc];
                if (nd < dist[nr][nc]) {
                    dist[nr][nc] = nd;
                    if (grid[nr][nc] == 0) dq.push_front({nr, nc}); else dq.push_back({nr, nc});
                }
            }
        }
        return dist[m - 1][n - 1];
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g) {   // try removing every subset of obstacles, smallest first
    int m = g.size(), n = g[0].size(); vector<int> obs;
    for (int i = 0; i < m * n; i++) if (g[i / n][i % n]) obs.push_back(i);
    int best = INT_MAX;
    for (int s = 0; s < (1 << obs.size()); s++) {
        int k = __builtin_popcount(s); if (k >= best) continue;
        vector<int> blocked(m * n, 0); for (size_t b = 0; b < obs.size(); b++) if (!(s >> b & 1)) blocked[obs[b]] = 1;
        vector<int> vis(m * n, 0); vis[0] = 1; queue<int> q; q.push(0);
        while (!q.empty()) { int u = q.front(); q.pop(); int r = u / n, c = u % n;
            int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
            for (int d = 0; d < 4; d++) { int a = r + dr[d], b = c + dc[d]; if (a >= 0 && b >= 0 && a < m && b < n && !blocked[a * n + b] && !vis[a * n + b]) { vis[a * n + b] = 1; q.push(a * n + b); } } }
        if (vis[m * n - 1]) best = k;
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{0,1,1},{1,1,0},{1,1,0}}; ok &= Solution().minimumObstacles(g) == 2; }
    { vector<vector<int>> g{{0,1,0,0,0},{0,1,0,1,0},{0,0,0,1,0}}; ok &= Solution().minimumObstacles(g) == 0; }
    mt19937 rng(157);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 4, n = 1 + rng() % 4; if (m * n < 2) n = 2;
        vector<vector<int>> g(m, vector<int>(n)); for (auto& r : g) for (auto& x : r) x = rng() % 2;
        g[0][0] = g[m - 1][n - 1] = 0;
        if (Solution().minimumObstacles(g) != brute(g)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2290" : "FAIL 2290") << "\n";
}
