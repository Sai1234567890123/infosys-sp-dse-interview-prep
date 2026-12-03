// LC 1254 Number of Closed Islands
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int m, n;
    void sink(vector<vector<int>>& g, int r, int c) {    // turn a whole land component into water
        if (r < 0 || c < 0 || r >= m || c >= n || g[r][c] != 0) return;
        g[r][c] = 1;
        sink(g, r + 1, c); sink(g, r - 1, c); sink(g, r, c + 1); sink(g, r, c - 1);
    }
public:
    int closedIsland(vector<vector<int>>& grid) {
        m = grid.size(); n = grid[0].size();
        // 1) islands touching the border are not closed: remove them first
        for (int r = 0; r < m; r++) { sink(grid, r, 0); sink(grid, r, n - 1); }
        for (int c = 0; c < n; c++) { sink(grid, 0, c); sink(grid, m - 1, c); }
        // 2) every remaining island is closed: count components
        int cnt = 0;
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++)
                if (grid[r][c] == 0) { cnt++; sink(grid, r, c); }
        return cnt;
    }
};
// ---- tests ----
int brute(vector<vector<int>> g) {     // DSU with a virtual "outside" node
    int m = g.size(), n = g[0].size(), O = m * n;
    vector<int> p(O + 1); iota(p.begin(), p.end(), 0);
    function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
    for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) if (!g[r][c]) {
        if (r == 0 || c == 0 || r == m - 1 || c == n - 1) p[f(r * n + c)] = f(O);
        if (r + 1 < m && !g[r + 1][c]) p[f(r * n + c)] = f((r + 1) * n + c);
        if (c + 1 < n && !g[r][c + 1]) p[f(r * n + c)] = f(r * n + c + 1);
    }
    set<int> roots;
    for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) if (!g[r][c] && f(r * n + c) != f(O)) roots.insert(f(r * n + c));
    return roots.size();
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> g, int exp) { int r = Solution().closedIsland(g); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk({{1,1,1,1,1,1,1,0},{1,0,0,0,0,1,1,0},{1,0,1,0,1,1,1,0},{1,0,0,0,0,1,0,1},{1,1,1,1,1,1,1,0}}, 2);
    chk({{0,0,1,0,0},{0,1,0,1,0},{0,1,1,1,0}}, 1);
    chk({{1,1,1,1,1,1,1},{1,0,0,0,0,0,1},{1,0,1,1,1,0,1},{1,0,1,0,1,0,1},{1,0,1,1,1,0,1},{1,0,0,0,0,0,1},{1,1,1,1,1,1,1}}, 2);
    mt19937 rng(53);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 7, n = 1 + rng() % 7; vector<vector<int>> g(m, vector<int>(n));
        for (auto &r : g) for (auto &x : r) x = rng() % 5 < 2 ? 0 : 1;
        chk(g, brute(g));
    }
    cout << (ok ? "OK 1254" : "FAIL 1254") << "\n";
}
