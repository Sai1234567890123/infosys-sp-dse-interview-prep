// LC 1091 Shortest Path in Binary Matrix
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int n = grid.size();
        if (grid[0][0] || grid[n - 1][n - 1]) return -1;     // start or end blocked
        vector<vector<int>> dist(n, vector<int>(n, 0));       // 0 = unvisited, else path length
        queue<pair<int,int>> q;
        q.push({0, 0}); dist[0][0] = 1;
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            if (r == n - 1 && c == n - 1) return dist[r][c];  // BFS reaches it first with the fewest cells
            for (int dr = -1; dr <= 1; dr++)
                for (int dc = -1; dc <= 1; dc++) {            // 8 directions
                    int nr = r + dr, nc = c + dc;
                    if (nr < 0 || nc < 0 || nr >= n || nc >= n) continue;
                    if (grid[nr][nc] || dist[nr][nc]) continue;
                    dist[nr][nc] = dist[r][c] + 1;            // mark when pushed, not when popped
                    q.push({nr, nc});
                }
        }
        return -1;
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& g) {   // Bellman-Ford style relaxation
    int n = g.size(); const int INF = 1e9;
    vector<vector<int>> d(n, vector<int>(n, INF));
    if (g[0][0]) return -1;
    d[0][0] = 1; bool ch = true;
    while (ch) {
        ch = false;
        for (int r = 0; r < n; r++) for (int c = 0; c < n; c++) if (!g[r][c] && d[r][c] < INF)
            for (int dr = -1; dr <= 1; dr++) for (int dc = -1; dc <= 1; dc++) {
                int a = r + dr, b = c + dc;
                if (a >= 0 && b >= 0 && a < n && b < n && !g[a][b] && d[a][b] > d[r][c] + 1) { d[a][b] = d[r][c] + 1; ch = true; }
            }
    }
    return (g[n - 1][n - 1] || d[n - 1][n - 1] == INF) ? -1 : d[n - 1][n - 1];
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{0,1},{1,0}}; ok &= Solution().shortestPathBinaryMatrix(g) == 2; }
    { vector<vector<int>> g{{0,0,0},{1,1,0},{1,1,0}}; ok &= Solution().shortestPathBinaryMatrix(g) == 4; }
    { vector<vector<int>> g{{1,0,0},{1,1,0},{1,1,0}}; ok &= Solution().shortestPathBinaryMatrix(g) == -1; }
    mt19937 rng(67);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 6; vector<vector<int>> g(n, vector<int>(n));
        for (auto &row : g) for (auto &x : row) x = rng() % 10 < 3;
        if (Solution().shortestPathBinaryMatrix(g) != brute(g)) ok = false;
    }
    cout << (ok ? "OK 1091" : "FAIL 1091") << "\n";
}
