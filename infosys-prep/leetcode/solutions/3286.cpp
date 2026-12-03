// LC 3286 Find a Safe Walk Through a Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool findSafeWalk(vector<vector<int>>& grid, int health) {
        int m = grid.size(), n = grid[0].size();
        // dist[r][c] = fewest unsafe cells on a path from (0,0) to (r,c), start cell included
        vector<vector<int>> dist(m, vector<int>(n, INT_MAX));
        deque<pair<int,int>> dq;
        dist[0][0] = grid[0][0];
        dq.push_back({0, 0});
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        while (!dq.empty()) {                       // 0-1 BFS: edge weight = grid value of the cell entered
            auto [r, c] = dq.front(); dq.pop_front();
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nc < 0 || nr >= m || nc >= n) continue;
                int nd = dist[r][c] + grid[nr][nc];
                if (nd < dist[nr][nc]) {
                    dist[nr][nc] = nd;
                    if (grid[nr][nc] == 0) dq.push_front({nr, nc});   // weight 0 -> front
                    else dq.push_back({nr, nc});                      // weight 1 -> back
                }
            }
        }
        return health - dist[m-1][n-1] >= 1;        // must arrive with at least 1 health
    }
};
// ---- tests ----
// brute: DFS over all simple paths on tiny grids
int bestCost;
void dfs(vector<vector<int>>& g, vector<vector<int>>& vis, int r, int c, int cost) {
    int m = g.size(), n = g[0].size();
    if (r == m-1 && c == n-1) { bestCost = min(bestCost, cost); return; }
    int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
    for (int d = 0; d < 4; d++) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nc < 0 || nr >= m || nc >= n || vis[nr][nc]) continue;
        vis[nr][nc] = 1; dfs(g, vis, nr, nc, cost + g[nr][nc]); vis[nr][nc] = 0;
    }
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{0,1,0,0,0},{0,1,0,1,0},{0,0,0,1,0}}; ok &= Solution().findSafeWalk(g, 1) == true; }
    { vector<vector<int>> g{{0,1,1,0,0,0},{1,0,1,0,0,0},{0,1,1,1,0,1},{0,0,1,0,1,0}}; ok &= Solution().findSafeWalk(g, 3) == false; }
    { vector<vector<int>> g{{1,1,1},{1,0,1},{1,1,1}}; ok &= Solution().findSafeWalk(g, 5) == true; }
    if (!ok) { cout << "FAIL 3286 examples\n"; return 0; }
    mt19937 rng(7);
    for (int it = 0; it < 400; it++) {
        int m = 1 + rng() % 3, n = 1 + rng() % 3; if (m * n < 2) n = 2;
        vector<vector<int>> g(m, vector<int>(n)); for (auto& row : g) for (auto& x : row) x = rng() % 2;
        int h = 1 + rng() % (m + n);
        vector<vector<int>> vis(m, vector<int>(n, 0)); vis[0][0] = 1; bestCost = INT_MAX;
        dfs(g, vis, 0, 0, g[0][0]);
        bool exp = h - bestCost >= 1;
        if (Solution().findSafeWalk(g, h) != exp) { cout << "FAIL 3286 brute\n"; return 0; }
    }
    cout << "OK 3286\n";
}
