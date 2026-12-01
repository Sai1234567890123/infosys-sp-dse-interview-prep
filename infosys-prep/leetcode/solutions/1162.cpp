// LC 1162 As Far from Land as Possible
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxDistance(vector<vector<int>>& grid) {
        int n = grid.size();
        vector<vector<int>> dist(n, vector<int>(n, -1));
        queue<pair<int,int>> q;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (grid[i][j] == 1) { dist[i][j] = 0; q.push({i, j}); }   // multi-source BFS from all land
        if (q.empty() || (int)q.size() == n * n) return -1;              // no land or no water
        int best = 0, dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            best = max(best, dist[r][c]);
            for (int t = 0; t < 4; t++) {
                int nr = r + dr[t], nc = c + dc[t];
                if (nr < 0 || nc < 0 || nr >= n || nc >= n || dist[nr][nc] != -1) continue;
                dist[nr][nc] = dist[r][c] + 1;
                q.push({nr, nc});
            }
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<vector<int>> g) {
    int n = g.size(), best = -1;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (!g[i][j]) {
        int d = INT_MAX;
        for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) if (g[a][b]) d = min(d, abs(a - i) + abs(b - j));
        if (d != INT_MAX) best = max(best, d);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{1,0,1},{0,0,0},{1,0,1}}; if (Solution().maxDistance(g) != 2) { ok = false; cout << "FAIL 1162 ex1\n"; } }
    { vector<vector<int>> g{{1,0,0},{0,0,0},{0,0,0}}; if (Solution().maxDistance(g) != 4) { ok = false; cout << "FAIL 1162 ex2\n"; } }
    mt19937 rng(13);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 6 + 1; vector<vector<int>> g(n, vector<int>(n)); for (auto& r : g) for (auto& x : r) x = rng() % 4 == 0;
        if (Solution().maxDistance(g) != brute(g)) { ok = false; cout << "FAIL 1162 brute\n"; break; }
    }
    if (ok) cout << "OK 1162\n";
}
