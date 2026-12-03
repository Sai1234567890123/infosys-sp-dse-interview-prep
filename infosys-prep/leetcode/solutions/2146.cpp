// LC 2146 K Highest Ranked Items Within a Price Range
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> highestRankedKItems(vector<vector<int>>& grid, vector<int>& pricing, vector<int>& start, int k) {
        int m = grid.size(), n = grid[0].size();
        vector<vector<int>> dist(m, vector<int>(n, -1));
        vector<array<int, 4>> items;              // (distance, price, row, col): sorting = ranking
        queue<pair<int,int>> q; q.push({start[0], start[1]}); dist[start[0]][start[1]] = 0;
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        while (!q.empty()) {                      // BFS gives shortest distance (all steps cost 1)
            auto [r, c] = q.front(); q.pop();
            int p = grid[r][c];
            if (p >= pricing[0] && p <= pricing[1]) items.push_back({dist[r][c], p, r, c});
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nc < 0 || nr >= m || nc >= n || grid[nr][nc] == 0 || dist[nr][nc] >= 0) continue;
                dist[nr][nc] = dist[r][c] + 1; q.push({nr, nc});
            }
        }
        sort(items.begin(), items.end());         // lexicographic order matches the 4 rank criteria
        vector<vector<int>> ans;
        for (int i = 0; i < (int)items.size() && i < k; i++) ans.push_back({items[i][2], items[i][3]});
        return ans;
    }
};
// ---- tests ----
vector<vector<int>> brute(vector<vector<int>>& g, vector<int>& pr, vector<int>& s, int k) {
    int m = g.size(), n = g[0].size(); const int INF = 1e9;
    vector<vector<int>> d(m, vector<int>(n, INF)); d[s[0]][s[1]] = 0;
    for (int rep = 0; rep < m * n; rep++)          // Bellman-Ford style relaxation
        for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) if (g[r][c] && d[r][c] < INF) {
            int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
            for (int t = 0; t < 4; t++) { int a = r + dr[t], b = c + dc[t];
                if (a >= 0 && b >= 0 && a < m && b < n && g[a][b]) d[a][b] = min(d[a][b], d[r][c] + 1); }
        }
    vector<array<int,4>> v;
    for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) if (d[r][c] < INF && g[r][c] >= pr[0] && g[r][c] <= pr[1]) v.push_back({d[r][c], g[r][c], r, c});
    sort(v.begin(), v.end()); vector<vector<int>> a;
    for (int i = 0; i < (int)v.size() && i < k; i++) a.push_back({v[i][2], v[i][3]});
    return a;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{1,2,0,1},{1,3,0,1},{0,2,5,1}}; vector<int> p{2,5}, s{0,0};
      ok &= Solution().highestRankedKItems(g, p, s, 3) == vector<vector<int>>{{0,1},{1,1},{2,1}}; }
    { vector<vector<int>> g{{1,2,0,1},{1,3,3,1},{0,2,5,1}}; vector<int> p{2,3}, s{2,3};
      ok &= Solution().highestRankedKItems(g, p, s, 2) == vector<vector<int>>{{2,1},{1,2}}; }
    { vector<vector<int>> g{{1,1,1},{0,0,1},{2,3,4}}; vector<int> p{2,3}, s{0,0};
      ok &= Solution().highestRankedKItems(g, p, s, 3) == vector<vector<int>>{{2,1},{2,0}}; }
    mt19937 rng(59);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5; vector<vector<int>> g(m, vector<int>(n));
        for (auto& row : g) for (auto& x : row) x = (rng() % 4 == 0) ? 0 : 1 + rng() % 6;
        vector<int> s{(int)(rng() % m), (int)(rng() % n)}; if (g[s[0]][s[1]] == 0) g[s[0]][s[1]] = 1;
        int lo = 2 + rng() % 4, hi = lo + rng() % 3; vector<int> p{lo, hi}; int k = 1 + rng() % (m * n);
        if (Solution().highestRankedKItems(g, p, s, k) != brute(g, p, s, k)) ok = false;
    }
    cout << (ok ? "OK 2146" : "FAIL 2146") << "\n";
}
