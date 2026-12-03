// LC 2812 Find the Safest Path in a Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumSafenessFactor(vector<vector<int>>& grid) {
        int n = grid.size();
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        // 1) multi-source BFS: dist[r][c] = Manhattan distance to the nearest thief
        vector<vector<int>> dist(n, vector<int>(n, -1));
        queue<pair<int,int>> q;
        for (int r = 0; r < n; r++)
            for (int c = 0; c < n; c++)
                if (grid[r][c] == 1) { dist[r][c] = 0; q.push({r, c}); }
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nc < 0 || nr >= n || nc >= n || dist[nr][nc] != -1) continue;
                dist[nr][nc] = dist[r][c] + 1;
                q.push({nr, nc});
            }
        }
        // 2) maximize the minimum dist along a path: Dijkstra with a max-heap on the bottleneck
        vector<vector<int>> best(n, vector<int>(n, -1));
        priority_queue<array<int,3>> pq;                 // {bottleneck so far, r, c}
        best[0][0] = dist[0][0];
        pq.push({dist[0][0], 0, 0});
        while (!pq.empty()) {
            auto [b, r, c] = pq.top(); pq.pop();
            if (r == n - 1 && c == n - 1) return b;      // first pop of the target is optimal
            if (b < best[r][c]) continue;
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nc < 0 || nr >= n || nc >= n) continue;
                int nb = min(b, dist[nr][nc]);
                if (nb > best[nr][nc]) { best[nr][nc] = nb; pq.push({nb, nr, nc}); }
            }
        }
        return 0;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g) {   // try each threshold from high to low, check reachability by DFS
    int n = g.size(); vector<vector<int>> d(n, vector<int>(n, INT_MAX));
    for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) for (int x = 0; x < n; x++) for (int y = 0; y < n; y++) if (g[x][y]) d[a][b] = min(d[a][b], abs(a - x) + abs(b - y));
    for (int th = 2 * n; th >= 0; th--) {
        if (d[0][0] < th) continue;
        vector<vector<int>> vis(n, vector<int>(n, 0)); vector<pair<int,int>> st = {{0, 0}}; vis[0][0] = 1;
        while (!st.empty()) { auto [r, c] = st.back(); st.pop_back(); int dr[4] = {1,-1,0,0}, dc[4] = {0,0,1,-1};
            for (int k = 0; k < 4; k++) { int nr = r + dr[k], nc = c + dc[k]; if (nr >= 0 && nc >= 0 && nr < n && nc < n && !vis[nr][nc] && d[nr][nc] >= th) { vis[nr][nc] = 1; st.push_back({nr, nc}); } } }
        if (vis[n - 1][n - 1]) return th;
    }
    return 0;
}
int main() {
    bool ok = true;
    vector<vector<vector<int>>> in = {{{1,0,0},{0,0,0},{0,0,1}},{{0,0,1},{0,0,0},{0,0,0}},{{0,0,0,1},{0,0,0,0},{0,0,0,0},{1,0,0,0}}};
    vector<int> out = {0,2,2};
    for (int i = 0; i < 3; i++) if (Solution().maximumSafenessFactor(in[i]) != out[i]) { ok = false; cout << "FAIL 2812 ex" << i + 1 << "\n"; }
    mt19937 rng(2812);
    for (int it = 0; it < 300 && ok; it++) {
        int n = rng() % 6 + 1; vector<vector<int>> g(n, vector<int>(n, 0)); bool any = false;
        for (auto& row : g) for (auto& x : row) { x = rng() % 6 == 0; any |= x; }
        if (!any) g[rng() % n][rng() % n] = 1;
        if (Solution().maximumSafenessFactor(g) != brute(g)) { ok = false; cout << "FAIL 2812 brute\n"; }
    }
    if (ok) cout << "OK 2812\n";
}
