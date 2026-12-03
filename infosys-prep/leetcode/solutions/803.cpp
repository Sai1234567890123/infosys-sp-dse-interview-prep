// LC 803 Bricks Falling When Hit
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par, sz;
    int find(int x) { return par[x] == x ? x : par[x] = find(par[x]); }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        par[b] = a; sz[a] += sz[b];
    }
public:
    vector<int> hitBricks(vector<vector<int>>& grid, vector<vector<int>>& hits) {
        int m = grid.size(), n = grid[0].size(), roof = m * n;   // extra node = the ceiling
        par.resize(m * n + 1); sz.assign(m * n + 1, 1);
        iota(par.begin(), par.end(), 0);
        vector<vector<int>> g = grid;
        for (auto& h : hits) g[h[0]][h[1]] = 0;                   // final state: all hits applied
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        auto link = [&](int r, int c) {                           // connect brick (r,c) to roof / neighbours
            if (r == 0) unite(r * n + c, roof);
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n && g[nr][nc]) unite(r * n + c, nr * n + nc);
            }
        };
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++)
                if (g[r][c]) link(r, c);
        vector<int> res(hits.size(), 0);
        for (int i = (int)hits.size() - 1; i >= 0; i--) {         // undo hits in reverse
            int r = hits[i][0], c = hits[i][1];
            if (!grid[r][c]) continue;                            // hit on empty cell: nothing falls
            int before = sz[find(roof)];
            g[r][c] = 1;
            link(r, c);
            int after = sz[find(roof)];
            res[i] = max(0, after - before - 1);                  // newly stable bricks, minus the hit brick
        }
        return res;
    }
};
// ---- tests ----
// brute: apply hits forward; after each hit BFS from the top row, every unreached brick falls
static vector<int> brute(vector<vector<int>> g, const vector<vector<int>>& hits) {
    int m = g.size(), n = g[0].size();
    auto settle = [&]() {
        vector<vector<int>> st(m, vector<int>(n, 0));
        queue<pair<int,int>> q;
        for (int c = 0; c < n; c++) if (g[0][c]) { st[0][c] = 1; q.push({0, c}); }
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n && g[nr][nc] && !st[nr][nc]) { st[nr][nc] = 1; q.push({nr, nc}); }
            }
        }
        int fell = 0;
        for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) if (g[r][c] && !st[r][c]) { g[r][c] = 0; fell++; }
        return fell;
    };
    settle();                                  // bricks that float from the start are not counted
    vector<int> res;
    for (auto& h : hits) {
        if (!g[h[0]][h[1]]) { res.push_back(0); continue; }
        g[h[0]][h[1]] = 0;
        res.push_back(settle());
    }
    return res;
}
int main() {
    bool ok = true;
    auto check = [&](vector<vector<int>> grid, vector<vector<int>> hits, vector<int> exp, const char* name) {
        Solution s;
        auto got = s.hitBricks(grid, hits);
        if (got != exp) { ok = false; printf("FAIL 803 %s\n", name); }
    };
    check({{1,0,0,0},{1,1,1,0}}, {{1,0}}, {2}, "ex1");
    check({{1,0,0,0},{1,1,0,0}}, {{1,1},{1,0}}, {0,0}, "ex2");
    mt19937 rng(52);
    for (int it = 0; it < 500 && ok; it++) {
        int m = rng() % 5 + 1, n = rng() % 5 + 1;
        vector<vector<int>> g(m, vector<int>(n));
        for (auto& row : g) for (auto& x : row) x = rng() % 4 != 0;
        vector<vector<int>> cells;
        for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) cells.push_back({r, c});
        shuffle(cells.begin(), cells.end(), rng);
        cells.resize(rng() % cells.size() + 1);
        Solution s;
        auto gcopy = g;
        if (s.hitBricks(gcopy, cells) != brute(g, cells)) { ok = false; printf("FAIL 803 brute case %d\n", it); }
    }
    if (ok) printf("OK 803\n");
}
