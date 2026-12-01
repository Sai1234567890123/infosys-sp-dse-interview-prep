// LC 542 01 Matrix
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> updateMatrix(vector<vector<int>>& mat) {
        int m = mat.size(), n = mat[0].size();
        vector<vector<int>> dist(m, vector<int>(n, -1));
        queue<pair<int,int>> q;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (mat[i][j] == 0) { dist[i][j] = 0; q.push({i, j}); }   // all zeros are BFS sources
        int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            for (int t = 0; t < 4; t++) {
                int nr = r + dr[t], nc = c + dc[t];
                if (nr < 0 || nc < 0 || nr >= m || nc >= n || dist[nr][nc] != -1) continue;
                dist[nr][nc] = dist[r][c] + 1;   // first visit = shortest distance
                q.push({nr, nc});
            }
        }
        return dist;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> g{{0,0,0},{0,1,0},{0,0,0}}; if (Solution().updateMatrix(g) != vector<vector<int>>{{0,0,0},{0,1,0},{0,0,0}}) { ok = false; cout << "FAIL 542 ex1\n"; } }
    { vector<vector<int>> g{{0,0,0},{0,1,0},{1,1,1}}; if (Solution().updateMatrix(g) != vector<vector<int>>{{0,0,0},{0,1,0},{1,2,1}}) { ok = false; cout << "FAIL 542 ex2\n"; } }
    mt19937 rng(14);
    for (int t = 0; t < 300; t++) {
        int m = rng() % 5 + 1, n = rng() % 5 + 1; vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (auto& x : r) x = rng() % 3 != 0;
        g[rng() % m][rng() % n] = 0;
        auto r = Solution().updateMatrix(g);
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) {
            int d = INT_MAX; for (int a = 0; a < m; a++) for (int b = 0; b < n; b++) if (!g[a][b]) d = min(d, abs(a - i) + abs(b - j));
            if (r[i][j] != d) ok = false;
        }
        if (!ok) { cout << "FAIL 542 brute\n"; break; }
    }
    if (ok) cout << "OK 542\n";
}
