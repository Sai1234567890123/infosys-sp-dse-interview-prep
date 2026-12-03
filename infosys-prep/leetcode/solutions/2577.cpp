// LC 2577 Minimum Time to Visit a Cell In a Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumTime(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        if (grid[0][1] > 1 && grid[1][0] > 1) return -1;  // stuck at the start, cannot even step back and forth
        // after the first step we can always waste time by moving back and forth (2 seconds per bounce)
        vector<vector<int>> dist(m, vector<int>(n, INT_MAX));
        priority_queue<array<int,3>, vector<array<int,3>>, greater<>> pq;   // Dijkstra on arrival time
        dist[0][0] = 0; pq.push({0, 0, 0});
        int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        while (!pq.empty()) {
            auto [t, r, c] = pq.top(); pq.pop();
            if (t > dist[r][c]) continue;
            if (r == m - 1 && c == n - 1) return t;
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= m || nc < 0 || nc >= n) continue;
                int nt = t + 1;
                if (nt < grid[nr][nc]) {
                    // wait by bouncing; arrival parity is fixed, so we may need one extra second
                    nt = grid[nr][nc] + ((grid[nr][nc] - nt) % 2);
                }
                if (nt < dist[nr][nc]) { dist[nr][nc] = nt; pq.push({nt, nr, nc}); }
            }
        }
        return -1;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size(), mx = 0;
    for (auto& r : g) for (int x : r) mx = max(mx, x);
    int T = mx + 2 * m * n + 4;
    vector<vector<char>> cur(m, vector<char>(n, 0)); cur[0][0] = 1;
    for (int t = 0; t <= T; t++) {
        if (cur[m - 1][n - 1]) return t;
        vector<vector<char>> nx(m, vector<char>(n, 0));
        for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) if (cur[r][c]) {
            int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
            for (int d = 0; d < 4; d++) { int a = r + dr[d], b = c + dc[d];
                if (a >= 0 && a < m && b >= 0 && b < n && g[a][b] <= t + 1) nx[a][b] = 1; }
        }
        cur = nx;
    }
    return -1;
}
int main() {
    bool good = true;
    auto check = [&](vector<vector<int>> g, int exp) {
        int got = Solution().minimumTime(g);
        if (got != exp) { good = false; printf("FAIL 2577 got %d exp %d\n", got, exp); }
    };
    check({{0,1,3,2},{5,1,2,5},{4,3,8,6}}, 7);
    check({{0,2,4},{3,2,1},{1,0,4}}, -1);
    mt19937 rng(48);
    for (int t = 0; t < 400 && good; t++) {
        int m = 2 + rng() % 4, n = 2 + rng() % 4;
        vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (auto& x : r) x = rng() % 12;
        g[0][0] = 0;
        check(g, brute(g));
    }
    if (good) puts("OK 2577");
}
