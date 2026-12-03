// LC 1391 Check if There is a Valid Path in a Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool hasValidPath(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        // directions: 0 up, 1 right, 2 down, 3 left ; open[t][d] = street type t has an opening towards d
        int dr[4] = {-1, 0, 1, 0}, dc[4] = {0, 1, 0, -1};
        bool open[7][4] = {{}, {0,1,0,1}, {1,0,1,0}, {0,0,1,1}, {0,1,1,0}, {1,0,0,1}, {1,1,0,0}};
        vector<vector<char>> seen(m, vector<char>(n, 0));
        queue<pair<int,int>> q; q.push({0, 0}); seen[0][0] = 1;
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            if (r == m - 1 && c == n - 1) return true;
            for (int d = 0; d < 4; d++) {
                if (!open[grid[r][c]][d]) continue;             // this street does not leave in direction d
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nc < 0 || nr >= m || nc >= n || seen[nr][nc]) continue;
                if (!open[grid[nr][nc]][(d + 2) % 4]) continue; // neighbour must open back towards us
                seen[nr][nc] = 1;
                q.push({nr, nc});
            }
        }
        return false;
    }
};
// ---- tests ----
// brute: DSU over cells, union two neighbours when both streets face each other
bool brute(vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size();
    vector<int> p(m * n); iota(p.begin(), p.end(), 0);
    function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
    auto hasR = [](int t) { return t == 1 || t == 4 || t == 6; };
    auto hasL = [](int t) { return t == 1 || t == 3 || t == 5; };
    auto hasD = [](int t) { return t == 2 || t == 3 || t == 4; };
    auto hasU = [](int t) { return t == 2 || t == 5 || t == 6; };
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) {
        if (j + 1 < n && hasR(g[i][j]) && hasL(g[i][j+1])) p[f(i*n+j)] = f(i*n+j+1);
        if (i + 1 < m && hasD(g[i][j]) && hasU(g[i+1][j])) p[f(i*n+j)] = f((i+1)*n+j);
    }
    return f(0) == f(m * n - 1);
}
int main() {
    bool ok = true;
    auto check = [&](vector<vector<int>> g, bool exp, const char* name) {
        bool r = Solution().hasValidPath(g); if (r != exp) { ok = false; cout << name << " got " << r << "\n"; }
    };
    check({{2,4,3},{6,5,2}}, true, "ex1");
    check({{1,2,1},{1,2,1}}, false, "ex2");
    check({{1,1,2}}, false, "ex3");
    mt19937 rng(1391);
    for (int it = 0; it < 1000 && ok; it++) {
        int m = 1 + rng() % 4, n = 1 + rng() % 4;
        vector<vector<int>> g(m, vector<int>(n)); for (auto& r : g) for (auto& x : r) x = 1 + rng() % 6;
        check(g, brute(g), "brute");
    }
    cout << (ok ? "OK 1391" : "FAIL 1391") << "\n";
}
