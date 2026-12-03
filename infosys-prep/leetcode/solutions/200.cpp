// LC 200 Number of Islands
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {
        int m = grid.size(), n = grid[0].size(), islands = 0;
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) {
            if (grid[i][j] != '1') continue;
            islands++;                                 // new unvisited land -> new island
            queue<pair<int,int>> q; q.push({i, j}); grid[i][j] = '0';   // sink it as we visit
            while (!q.empty()) {
                auto [r, c] = q.front(); q.pop();
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr >= 0 && nc >= 0 && nr < m && nc < n && grid[nr][nc] == '1') { grid[nr][nc] = '0'; q.push({nr, nc}); }
                }
            }
        }
        return islands;
    }
};
// ---- tests ----
int brute(const vector<vector<char>>& g) {            // DSU count
    int m = g.size(), n = g[0].size(); vector<int> p(m * n); iota(p.begin(), p.end(), 0);
    function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
    int comps = 0;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (g[i][j] == '1') comps++;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (g[i][j] == '1') {
        if (i + 1 < m && g[i+1][j] == '1' && f(i*n+j) != f((i+1)*n+j)) { p[f(i*n+j)] = f((i+1)*n+j); comps--; }
        if (j + 1 < n && g[i][j+1] == '1' && f(i*n+j) != f(i*n+j+1)) { p[f(i*n+j)] = f(i*n+j+1); comps--; }
    }
    return comps;
}
vector<vector<char>> conv(vector<string> rows) { vector<vector<char>> g; for (auto& r : rows) g.push_back(vector<char>(r.begin(), r.end())); return g; }
int main() {
    bool ok = true;
    { auto g = conv({"11110","11010","11000","00000"}); ok &= Solution().numIslands(g) == 1; }
    { auto g = conv({"11000","11000","00100","00011"}); ok &= Solution().numIslands(g) == 3; }
    mt19937 rng(73);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 7, n = 1 + rng() % 7; vector<vector<char>> g(m, vector<char>(n));
        for (auto& r : g) for (auto& v : r) v = rng() % 2 ? '1' : '0';
        int e = brute(g);
        if (Solution().numIslands(g) != e) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 200" : "FAIL 200") << "\n";
}
