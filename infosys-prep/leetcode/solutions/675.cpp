// LC 675 Cut Off Trees for Golf Event
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int m, n;
    // plain BFS on the grid: fewest steps from (sr,sc) to (tr,tc), -1 if blocked
    int bfs(vector<vector<int>>& f, int sr, int sc, int tr, int tc) {
        if (sr == tr && sc == tc) return 0;
        vector<vector<int>> dist(m, vector<int>(n, -1));
        queue<pair<int,int>> q; q.push({sr, sc}); dist[sr][sc] = 0;
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nc < 0 || nr >= m || nc >= n || f[nr][nc] == 0 || dist[nr][nc] != -1) continue;
                dist[nr][nc] = dist[r][c] + 1;
                if (nr == tr && nc == tc) return dist[nr][nc];
                q.push({nr, nc});
            }
        }
        return -1;
    }
public:
    int cutOffTree(vector<vector<int>>& forest) {
        m = forest.size(); n = forest[0].size();
        vector<array<int,3>> trees;                       // (height, r, c)
        for (int r = 0; r < m; r++) for (int c = 0; c < n; c++)
            if (forest[r][c] > 1) trees.push_back({forest[r][c], r, c});
        sort(trees.begin(), trees.end());                 // the cutting order is forced: shortest first
        int r = 0, c = 0, total = 0;
        for (auto& [h, tr, tc] : trees) {
            int d = bfs(forest, r, c, tr, tc);            // cut trees become 1, still walkable: grid never changes
            if (d < 0) return -1;
            total += d;
            r = tr; c = tc;
        }
        return total;
    }
};
// ---- tests ----
int brute(vector<vector<int>> f) {
    int m = f.size(), n = f[0].size(), N = m * n; const int INF = 1e9;
    vector<vector<int>> D(N, vector<int>(N, INF));
    for (int i = 0; i < N; i++) D[i][i] = 0;
    for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) {
        if (r + 1 < m && f[r][c] && f[r+1][c]) D[r*n+c][(r+1)*n+c] = D[(r+1)*n+c][r*n+c] = 1;
        if (c + 1 < n && f[r][c] && f[r][c+1]) D[r*n+c][r*n+c+1] = D[r*n+c+1][r*n+c] = 1;
    }
    for (int k = 0; k < N; k++) for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) D[i][j] = min(D[i][j], D[i][k] + D[k][j]);
    vector<pair<int,int>> t; for (int i = 0; i < N; i++) if (f[i/n][i%n] > 1) t.push_back({f[i/n][i%n], i});
    sort(t.begin(), t.end()); int cur = 0, tot = 0;
    for (auto &p : t) { if (D[cur][p.second] >= INF) return -1; tot += D[cur][p.second]; cur = p.second; }
    return tot;
}
int main() {
    bool ok = true;
    { vector<vector<int>> f{{1,2,3},{0,0,4},{7,6,5}}; ok &= Solution().cutOffTree(f) == 6; }
    { vector<vector<int>> f{{1,2,3},{0,0,0},{7,6,5}}; ok &= Solution().cutOffTree(f) == -1; }
    { vector<vector<int>> f{{2,3,4},{0,0,5},{8,7,6}}; ok &= Solution().cutOffTree(f) == 6; }
    mt19937 rng(29);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5; vector<vector<int>> f(m, vector<int>(n));
        vector<int> hs(m * n); iota(hs.begin(), hs.end(), 2); shuffle(hs.begin(), hs.end(), rng);
        int idx = 0;
        for (auto &row : f) for (auto &x : row) { int t = rng() % 4; x = t == 0 ? 0 : t == 1 ? 1 : hs[idx++]; }
        if (f[0][0] == 0) f[0][0] = 1;
        bool any = false; for (auto &row : f) for (int x : row) if (x > 1) any = true;
        if (!any) continue;
        if (Solution().cutOffTree(f) != brute(f)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 675" : "FAIL 675") << "\n";
}
