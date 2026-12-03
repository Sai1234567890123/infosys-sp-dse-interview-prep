// LC 1568 Minimum Number of Days to Disconnect Island
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int countIslands(vector<vector<int>>& g) {
        int m = g.size(), n = g[0].size(), cnt = 0;
        vector<vector<bool>> seen(m, vector<bool>(n, false));
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) {
            if (!g[i][j] || seen[i][j]) continue;
            cnt++;                                   // new island: flood fill it
            queue<pair<int,int>> q; q.push({i, j}); seen[i][j] = true;
            while (!q.empty()) {
                auto [r, c] = q.front(); q.pop();
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr >= 0 && nc >= 0 && nr < m && nc < n && g[nr][nc] && !seen[nr][nc]) { seen[nr][nc] = true; q.push({nr, nc}); }
                }
            }
        }
        return cnt;
    }
public:
    int minDays(vector<vector<int>>& grid) {
        if (countIslands(grid) != 1) return 0;       // already disconnected
        int m = grid.size(), n = grid[0].size();
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) {
            if (!grid[i][j]) continue;
            grid[i][j] = 0;                          // try removing this single land cell
            bool split = countIslands(grid) != 1;
            grid[i][j] = 1;
            if (split) return 1;
        }
        return 2;                                    // a corner-most land cell can always be cut off with 2 removals
    }
};
// ---- tests ----
int islands(vector<vector<int>> g) {
    int m = g.size(), n = g[0].size(), c = 0;
    function<void(int,int)> f = [&](int r, int cc) { if (r < 0 || cc < 0 || r >= m || cc >= n || !g[r][cc]) return; g[r][cc] = 0; f(r+1,cc); f(r-1,cc); f(r,cc+1); f(r,cc-1); };
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (g[i][j]) { c++; f(i, j); }
    return c;
}
int brute(vector<vector<int>> g) {                  // try removing 0..3 land cells, every combination
    int m = g.size(), n = g[0].size(); vector<pair<int,int>> land;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (g[i][j]) land.push_back({i, j});
    int L = land.size();
    if (islands(g) != 1) return 0;
    for (int a = 0; a < L; a++) { auto h = g; h[land[a].first][land[a].second] = 0; if (islands(h) != 1) return 1; }
    for (int a = 0; a < L; a++) for (int b = a + 1; b < L; b++) { auto h = g; h[land[a].first][land[a].second] = 0; h[land[b].first][land[b].second] = 0; if (islands(h) != 1) return 2; }
    return 3;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{0,1,1,0},{0,1,1,0},{0,0,0,0}}; ok &= Solution().minDays(g) == 2; }
    { vector<vector<int>> g{{1,1}}; ok &= Solution().minDays(g) == 2; }
    if (!ok) { cout << "FAIL 1568 examples\n"; return 0; }
    mt19937 rng(109);
    for (int it = 0; it < 400; it++) {
        int m = 1 + rng() % 4, n = 1 + rng() % 4; vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (auto& x : r) x = rng() % 4 != 0;
        if (Solution().minDays(g) != brute(g)) { cout << "FAIL 1568 brute\n"; return 0; }
    }
    cout << "OK 1568\n";
}
