// LC 934 Shortest Bridge
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int shortestBridge(vector<vector<int>>& grid) {
        int n = grid.size();
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        vector<vector<int>> dist(n, vector<int>(n, -1));
        queue<pair<int,int>> q;
        // 1) find any land cell and flood-fill its whole island; all of it becomes BFS sources at distance 0
        for (int i = 0; i < n && q.empty(); i++)
            for (int j = 0; j < n && q.empty(); j++)
                if (grid[i][j] == 1) {
                    vector<pair<int,int>> st{{i, j}}; dist[i][j] = 0;
                    while (!st.empty()) {
                        auto [r, c] = st.back(); st.pop_back(); q.push({r, c});
                        for (int d = 0; d < 4; d++) {
                            int nr = r + dr[d], nc = c + dc[d];
                            if (nr < 0 || nc < 0 || nr >= n || nc >= n) continue;
                            if (grid[nr][nc] == 1 && dist[nr][nc] == -1) { dist[nr][nc] = 0; st.push_back({nr, nc}); }
                        }
                    }
                }
        // 2) BFS outward through water; the first land cell reached belongs to the other island
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nc < 0 || nr >= n || nc >= n || dist[nr][nc] != -1) continue;
                if (grid[nr][nc] == 1) return dist[r][c];   // water cells flipped so far
                dist[nr][nc] = dist[r][c] + 1;
                q.push({nr, nc});
            }
        }
        return -1;
    }
};
// ---- tests ----
// label islands; return number of islands and fill comp ids
int label(const vector<vector<int>>& g, vector<vector<int>>& comp) {
    int n = g.size(), k = 0; comp.assign(n, vector<int>(n, -1));
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (g[i][j] && comp[i][j] < 0) {
        vector<pair<int,int>> st{{i, j}}; comp[i][j] = k;
        while (!st.empty()) { auto [r, c] = st.back(); st.pop_back();
            int dr[4] = {1,-1,0,0}, dc[4] = {0,0,1,-1};
            for (int d = 0; d < 4; d++) { int a = r + dr[d], b = c + dc[d];
                if (a >= 0 && b >= 0 && a < n && b < n && g[a][b] && comp[a][b] < 0) { comp[a][b] = k; st.push_back({a, b}); } } }
        k++;
    }
    return k;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{0,1},{1,0}}; ok &= Solution().shortestBridge(g) == 1; }
    { vector<vector<int>> g{{0,1,0},{0,0,0},{0,0,1}}; ok &= Solution().shortestBridge(g) == 2; }
    { vector<vector<int>> g{{1,1,1,1,1},{1,0,0,0,1},{1,0,1,0,1},{1,0,0,0,1},{1,1,1,1,1}}; ok &= Solution().shortestBridge(g) == 1; }
    mt19937 rng(4); int tested = 0;
    while (tested < 400 && ok) {
        int n = 2 + rng() % 6; vector<vector<int>> g(n, vector<int>(n));
        for (auto &r : g) for (auto &x : r) x = rng() % 3 == 0;
        vector<vector<int>> comp; if (label(g, comp) != 2) continue;
        tested++;
        int best = INT_MAX;   // brute: closest pair of cells from different islands, Manhattan - 1
        for (int a = 0; a < n * n; a++) for (int b = 0; b < n * n; b++) {
            int r1 = a / n, c1 = a % n, r2 = b / n, c2 = b % n;
            if (g[r1][c1] && g[r2][c2] && comp[r1][c1] == 0 && comp[r2][c2] == 1) best = min(best, abs(r1-r2) + abs(c1-c2) - 1);
        }
        if (Solution().shortestBridge(g) != best) ok = false;
    }
    cout << (ok ? "OK 934" : "FAIL 934") << "\n";
}
