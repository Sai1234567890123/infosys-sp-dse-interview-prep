// LC 1034 Coloring A Border
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> colorBorder(vector<vector<int>>& grid, int row, int col, int color) {
        int m = grid.size(), n = grid[0].size(), orig = grid[row][col];
        vector<vector<bool>> inComp(m, vector<bool>(n, false));
        vector<pair<int,int>> border;
        queue<pair<int,int>> q; q.push({row, col}); inComp[row][col] = true;
        int dr[] = {1,-1,0,0}, dc[] = {0,0,1,-1};
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            bool isBorder = false;
            for (int d = 0; d < 4; d++) {
                int a = r + dr[d], b = c + dc[d];
                if (a < 0 || b < 0 || a >= m || b >= n || grid[a][b] != orig) { isBorder = true; continue; }
                if (!inComp[a][b]) { inComp[a][b] = true; q.push({a, b}); }
            }
            if (isBorder) border.push_back({r, c});
        }
        // recolor only after the search, so new colors do not confuse the "same color" test
        for (auto [r, c] : border) grid[r][c] = color;
        return grid;
    }
};
// ---- tests ----
vector<vector<int>> brute(vector<vector<int>> g, int row, int col, int color) {
    int m = g.size(), n = g[0].size(); vector<vector<int>> comp(m, vector<int>(n, 0));
    function<void(int,int)> f = [&](int r, int c) {
        if (r < 0 || c < 0 || r >= m || c >= n || comp[r][c] || g[r][c] != g[row][col]) return;
        comp[r][c] = 1; f(r+1, c); f(r-1, c); f(r, c+1); f(r, c-1); };
    f(row, col); auto res = g;
    for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) if (comp[r][c]) {
        bool bd = r == 0 || c == 0 || r == m - 1 || c == n - 1 || !comp[r-1][c] || !comp[r+1][c] || !comp[r][c-1] || !comp[r][c+1];
        if (bd) res[r][c] = color; }
    return res;
}
int main() {
    bool ok = true;
    vector<tuple<vector<vector<int>>, int, int, int, vector<vector<int>>>> ex = {
        {{{1,1},{1,2}}, 0, 0, 3, {{3,3},{3,2}}},
        {{{1,2,2},{2,3,2}}, 0, 1, 3, {{1,3,3},{2,3,3}}},
        {{{1,1,1},{1,1,1},{1,1,1}}, 1, 1, 2, {{2,2,2},{2,1,2},{2,2,2}}}};
    for (auto& [g, r, c, col, e] : ex) { Solution s; auto gg = g; if (s.colorBorder(gg, r, c, col) != e) { ok = false; cout << "FAIL 1034 example\n"; } }
    mt19937 rng(1034);
    for (int it = 0; it < 500 && ok; it++) {
        int m = rng() % 6 + 1, n = rng() % 6 + 1; vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (int& x : r) x = rng() % 3 + 1;
        int r = rng() % m, c = rng() % n, col = rng() % 3 + 1;
        auto e = brute(g, r, c, col); Solution s;
        if (s.colorBorder(g, r, c, col) != e) { ok = false; cout << "FAIL 1034 brute\n"; }
    }
    if (ok) cout << "OK 1034\n";
}
