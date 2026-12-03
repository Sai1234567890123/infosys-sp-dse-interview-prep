// LC 1368 Minimum Cost to Make at Least One Valid Path in a Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minCost(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        // sign 1 right, 2 left, 3 down, 4 up
        int dr[5] = {0, 0, 0, 1, -1}, dc[5] = {0, 1, -1, 0, 0};
        vector<vector<int>> dist(m, vector<int>(n, INT_MAX));
        deque<pair<int,int>> dq;                     // 0-1 BFS: cost-0 moves to the front, cost-1 to the back
        dist[0][0] = 0; dq.push_back({0, 0});
        while (!dq.empty()) {
            auto [r, c] = dq.front(); dq.pop_front();
            for (int d = 1; d <= 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nc < 0 || nr >= m || nc >= n) continue;
                int w = (grid[r][c] == d) ? 0 : 1;   // following the sign is free, changing it costs 1
                if (dist[r][c] + w < dist[nr][nc]) {
                    dist[nr][nc] = dist[r][c] + w;
                    if (w == 0) dq.push_front({nr, nc}); else dq.push_back({nr, nc});
                }
            }
        }
        return dist[m - 1][n - 1];
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g) {   // try every grid of signs, keep the fewest changes that create a valid path
    int m = g.size(), n = g[0].size(), cells = m * n, best = INT_MAX;
    int dr[5] = {0, 0, 0, 1, -1}, dc[5] = {0, 1, -1, 0, 0};
    vector<int> sgn(cells);
    long long total = 1; for (int i = 0; i < cells; i++) total *= 4;
    for (long long code = 0; code < total; code++) {
        long long x = code; int changes = 0;
        for (int i = 0; i < cells; i++) { sgn[i] = 1 + x % 4; x /= 4; changes += sgn[i] != g[i / n][i % n]; }
        if (changes >= best) continue;
        int r = 0, c = 0;
        for (int step = 0; step <= cells; step++) {
            if (r == m - 1 && c == n - 1) { best = changes; break; }
            int s = sgn[r * n + c]; r += dr[s]; c += dc[s];
            if (r < 0 || c < 0 || r >= m || c >= n) break;
        }
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{1,1,1,1},{2,2,2,2},{1,1,1,1},{2,2,2,2}}; ok &= Solution().minCost(g) == 3; }
    { vector<vector<int>> g{{1,1,3},{3,2,2},{1,1,4}}; ok &= Solution().minCost(g) == 0; }
    { vector<vector<int>> g{{1,2},{4,3}}; ok &= Solution().minCost(g) == 1; }
    mt19937 rng(149);
    for (int it = 0; it < 200 && ok; it++) {
        int m = 1 + rng() % 3, n = 1 + rng() % 3; if (m * n > 8) n = 8 / m;
        vector<vector<int>> g(m, vector<int>(n)); for (auto& r : g) for (auto& x : r) x = 1 + rng() % 4;
        if (Solution().minCost(g) != brute(g)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1368" : "FAIL 1368") << "\n";
}
