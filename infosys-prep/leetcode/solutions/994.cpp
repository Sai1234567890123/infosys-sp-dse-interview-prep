// LC 994 Rotting Oranges
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size(), fresh = 0;
        queue<pair<int,int>> q;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 2) q.push({i, j});      // all rotten oranges start together
                else if (grid[i][j] == 1) fresh++;
            }
        int minutes = 0, dr[] = {1,-1,0,0}, dc[] = {0,0,1,-1};
        while (!q.empty() && fresh > 0) {               // one BFS level = one minute
            int sz = q.size();
            while (sz--) {
                auto [r, c] = q.front(); q.pop();
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr < 0 || nc < 0 || nr >= m || nc >= n || grid[nr][nc] != 1) continue;
                    grid[nr][nc] = 2; fresh--; q.push({nr, nc});
                }
            }
            minutes++;
        }
        return fresh == 0 ? minutes : -1;
    }
};
// ---- tests ----
int brute(vector<vector<int>> g) {   // literal minute-by-minute simulation
    int m = g.size(), n = g[0].size();
    for (int t = 0;; t++) {
        int fresh = 0; for (auto& r : g) for (int x : r) fresh += x == 1;
        if (!fresh) return t;
        auto ng = g; bool ch = false;
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (g[i][j] == 1) {
            if ((i && g[i-1][j] == 2) || (i + 1 < m && g[i+1][j] == 2) || (j && g[i][j-1] == 2) || (j + 1 < n && g[i][j+1] == 2)) { ng[i][j] = 2; ch = true; }
        }
        if (!ch) return -1;
        g = ng;
    }
}
int main() {
    bool ok = true;
    vector<pair<vector<vector<int>>, int>> ex = {
        {{{2,1,1},{1,1,0},{0,1,1}}, 4}, {{{2,1,1},{0,1,1},{1,0,1}}, -1}, {{{0,2}}, 0}};
    for (auto& [g, e] : ex) { Solution s; auto gg = g; if (s.orangesRotting(gg) != e) { ok = false; cout << "FAIL 994 example\n"; } }
    mt19937 rng(994);
    for (int it = 0; it < 500 && ok; it++) {
        int m = rng() % 5 + 1, n = rng() % 5 + 1; vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (int& x : r) x = rng() % 3;
        Solution s; auto gg = g;
        if (s.orangesRotting(gg) != brute(g)) { ok = false; cout << "FAIL 994 brute\n"; }
    }
    if (ok) cout << "OK 994\n";
}
