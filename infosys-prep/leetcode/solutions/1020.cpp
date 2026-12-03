// LC 1020 Number of Enclaves
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numEnclaves(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        queue<pair<int,int>> q;
        // start a BFS from every land cell on the border: those cells can walk off
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++)
            if ((i == 0 || j == 0 || i == m - 1 || j == n - 1) && grid[i][j] == 1) { grid[i][j] = 0; q.push({i, j}); }
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nc >= 0 && nr < m && nc < n && grid[nr][nc] == 1) { grid[nr][nc] = 0; q.push({nr, nc}); }
            }
        }
        int cnt = 0;                                   // land left over cannot reach the border
        for (auto& row : grid) for (int v : row) cnt += v;
        return cnt;
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size(), cnt = 0;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (g[i][j]) {
        vector<vector<int>> vis(m, vector<int>(n, 0)); bool esc = false;
        function<void(int,int)> dfs = [&](int r, int c) {
            if (r < 0 || c < 0 || r >= m || c >= n) { esc = true; return; }
            if (!g[r][c] || vis[r][c]) return;
            vis[r][c] = 1;
            dfs(r+1,c); dfs(r-1,c); dfs(r,c+1); dfs(r,c-1);
        };
        dfs(i, j); if (!esc) cnt++;
    }
    return cnt;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{0,0,0,0},{1,0,1,0},{0,1,1,0},{0,0,0,0}}; ok &= Solution().numEnclaves(g) == 3; }
    { vector<vector<int>> g{{0,1,1,0},{0,0,1,0},{0,0,1,0},{0,0,0,0}}; ok &= Solution().numEnclaves(g) == 0; }
    mt19937 rng(67);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6; vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (auto& v : r) v = rng() % 3 != 0;
        int e = brute(g);
        if (Solution().numEnclaves(g) != e) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1020" : "FAIL 1020") << "\n";
}
