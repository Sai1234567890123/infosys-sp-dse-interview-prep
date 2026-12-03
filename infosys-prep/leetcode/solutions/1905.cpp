// LC 1905 Count Sub Islands
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countSubIslands(vector<vector<int>>& grid1, vector<vector<int>>& grid2) {
        int m = grid2.size(), n = grid2[0].size(), ans = 0;
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                if (grid2[i][j] != 1) continue;
                // flood-fill this island of grid2 (iterative, so no deep recursion)
                bool sub = true;
                vector<pair<int,int>> st{{i, j}};
                grid2[i][j] = 2;                          // mark visited
                while (!st.empty()) {
                    auto [r, c] = st.back(); st.pop_back();
                    if (grid1[r][c] == 0) sub = false;    // one cell is water in grid1 -> not a sub-island
                    for (int d = 0; d < 4; d++) {
                        int nr = r + dr[d], nc = c + dc[d];
                        if (nr < 0 || nc < 0 || nr >= m || nc >= n || grid2[nr][nc] != 1) continue;
                        grid2[nr][nc] = 2;
                        st.push_back({nr, nc});
                    }
                }
                if (sub) ans++;                           // keep scanning the whole island even if sub == false
            }
        return ans;
    }
};
// ---- tests ----
// brute: label grid1 islands, label grid2 islands; a grid2 island counts if every cell is land in grid1 with one label
int brute(vector<vector<int>> g1, vector<vector<int>> g2) {
    int m = g1.size(), n = g1[0].size();
    auto label = [&](vector<vector<int>>& g) {
        vector<vector<int>> L(m, vector<int>(n, -1)); int id = 0;
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (g[i][j] && L[i][j] < 0) {
            queue<pair<int,int>> q; q.push({i, j}); L[i][j] = id;
            while (!q.empty()) { auto [r, c] = q.front(); q.pop();
                int dr[4] = {1,-1,0,0}, dc[4] = {0,0,1,-1};
                for (int d = 0; d < 4; d++) { int a = r + dr[d], b = c + dc[d];
                    if (a >= 0 && b >= 0 && a < m && b < n && g[a][b] && L[a][b] < 0) { L[a][b] = id; q.push({a, b}); } } }
            id++;
        }
        return make_pair(L, id);
    };
    auto [L1, c1] = label(g1); auto [L2, c2] = label(g2);
    int ans = 0;
    for (int k = 0; k < c2; k++) {
        set<int> s; bool ok = true;
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (L2[i][j] == k) { if (L1[i][j] < 0) ok = false; else s.insert(L1[i][j]); }
        if (ok && s.size() == 1) ans++;
    }
    return ans;
}
int main() {
    bool ok = true;
    {
        vector<vector<int>> a{{1,1,1,0,0},{0,1,1,1,1},{0,0,0,0,0},{1,0,0,0,0},{1,1,0,1,1}}, b{{1,1,1,0,0},{0,0,1,1,1},{0,1,0,0,0},{1,0,1,1,0},{0,1,0,1,0}};
        int r = Solution().countSubIslands(a, b); if (r != 3) { ok = false; cout << "ex1 got " << r << "\n"; }
    }
    {
        vector<vector<int>> a{{1,0,1,0,1},{1,1,1,1,1},{0,0,0,0,0},{1,1,1,1,1},{1,0,1,0,1}}, b{{0,0,0,0,0},{1,1,1,1,1},{0,1,0,1,0},{0,1,0,1,0},{1,0,0,0,1}};
        int r = Solution().countSubIslands(a, b); if (r != 2) { ok = false; cout << "ex2 got " << r << "\n"; }
    }
    mt19937 rng(1905);
    for (int it = 0; it < 500 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6;
        vector<vector<int>> a(m, vector<int>(n)), b(m, vector<int>(n));
        for (auto& r : a) for (auto& x : r) x = rng() % 3 != 0;
        for (auto& r : b) for (auto& x : r) x = rng() % 2;
        int e = brute(a, b); int r = Solution().countSubIslands(a, b);
        if (r != e) { ok = false; cout << "brute mismatch " << r << " vs " << e << "\n"; }
    }
    cout << (ok ? "OK 1905" : "FAIL 1905") << "\n";
}
