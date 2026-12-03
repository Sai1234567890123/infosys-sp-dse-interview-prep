// LC 827 Making A Large Island
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int largestIsland(vector<vector<int>>& grid) {
        int n = grid.size();
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        vector<int> area = {0, 0};          // island ids start at 2 so they don't clash with 0/1
        int id = 2, best = 0;
        for (int r = 0; r < n; r++)
            for (int c = 0; c < n; c++) {
                if (grid[r][c] != 1) continue;
                int sz = 0;                 // flood fill: relabel this island with id, count its cells
                vector<pair<int,int>> st = {{r, c}};
                grid[r][c] = id;
                while (!st.empty()) {
                    auto [x, y] = st.back(); st.pop_back(); sz++;
                    for (int d = 0; d < 4; d++) {
                        int nx = x + dr[d], ny = y + dc[d];
                        if (nx >= 0 && ny >= 0 && nx < n && ny < n && grid[nx][ny] == 1) { grid[nx][ny] = id; st.push_back({nx, ny}); }
                    }
                }
                area.push_back(sz);
                best = max(best, sz);       // case: no 0 is flipped (or flipping does not help)
                id++;
            }
        for (int r = 0; r < n; r++)
            for (int c = 0; c < n; c++) {
                if (grid[r][c] != 0) continue;
                int ids[4], k = 0, total = 1;  // flipping this 0 joins all distinct neighbouring islands
                for (int d = 0; d < 4; d++) {
                    int nx = r + dr[d], ny = c + dc[d];
                    if (nx < 0 || ny < 0 || nx >= n || ny >= n || grid[nx][ny] < 2) continue;
                    int g = grid[nx][ny];
                    if (find(ids, ids + k, g) != ids + k) continue;   // same island seen from two sides
                    ids[k++] = g;
                    total += area[g];
                }
                best = max(best, total);
            }
        return best;
    }
};
// ---- tests ----
int largest(const vector<vector<int>>& g) {
    int n = g.size(), best = 0; vector<vector<int>> vis(n, vector<int>(n, 0));
    for (int r = 0; r < n; r++) for (int c = 0; c < n; c++) if (g[r][c] && !vis[r][c]) {
        int s = 0; queue<pair<int,int>> q; q.push({r, c}); vis[r][c] = 1;
        while (!q.empty()) { auto [x, y] = q.front(); q.pop(); s++; int dx[4] = {1,-1,0,0}, dy[4] = {0,0,1,-1};
            for (int d = 0; d < 4; d++) { int a = x + dx[d], b = y + dy[d]; if (a >= 0 && b >= 0 && a < n && b < n && g[a][b] && !vis[a][b]) { vis[a][b] = 1; q.push({a, b}); } } }
        best = max(best, s);
    }
    return best;
}
int brute(vector<vector<int>> g) {
    int n = g.size(), best = largest(g);
    for (int r = 0; r < n; r++) for (int c = 0; c < n; c++) if (!g[r][c]) { g[r][c] = 1; best = max(best, largest(g)); g[r][c] = 0; }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{1,0},{0,1}}; ok &= Solution().largestIsland(g) == 3; }
    { vector<vector<int>> g{{1,1},{1,0}}; ok &= Solution().largestIsland(g) == 4; }
    { vector<vector<int>> g{{1,1},{1,1}}; ok &= Solution().largestIsland(g) == 4; }
    mt19937 rng(59);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6; vector<vector<int>> g(n, vector<int>(n)); for (auto &r : g) for (auto &x : r) x = rng() % 2;
        auto h = g;
        if (Solution().largestIsland(h) != brute(g)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 827" : "FAIL 827") << "\n";
}
