// LC 778 Swim in Rising Water
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int swimInWater(vector<vector<int>>& grid) {
        int n = grid.size();
        // best[i][j] = smallest possible "highest elevation on the path" from (0,0) to (i,j)
        vector<vector<int>> best(n, vector<int>(n, INT_MAX));
        priority_queue<array<int,3>, vector<array<int,3>>, greater<>> pq;   // {time, r, c}
        best[0][0] = grid[0][0]; pq.push({grid[0][0], 0, 0});
        int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        while (!pq.empty()) {
            auto [t, r, c] = pq.top(); pq.pop();
            if (t > best[r][c]) continue;
            if (r == n - 1 && c == n - 1) return t;           // first pop of target is optimal
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nc < 0 || nr >= n || nc >= n) continue;
                int nt = max(t, grid[nr][nc]);                  // path cost = max elevation seen
                if (nt < best[nr][nc]) { best[nr][nc] = nt; pq.push({nt, nr, nc}); }
            }
        }
        return -1;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g) {
    int n = g.size();
    for (int t = 0;; t++) {        // try every water level, flood fill
        if (g[0][0] > t) continue;
        vector<vector<int>> v(n, vector<int>(n, 0)); queue<pair<int,int>> q; q.push({0, 0}); v[0][0] = 1;
        while (!q.empty()) { auto [r, c] = q.front(); q.pop(); int dr[] = {1,-1,0,0}, dc[] = {0,0,1,-1};
            for (int d = 0; d < 4; d++) { int a = r + dr[d], b = c + dc[d]; if (a >= 0 && b >= 0 && a < n && b < n && !v[a][b] && g[a][b] <= t) { v[a][b] = 1; q.push({a, b}); } } }
        if (v[n - 1][n - 1]) return t;
    }
}
int main() {
    bool ok = true;
    { vector<vector<int>> g = {{0,2},{1,3}}; if (Solution().swimInWater(g) != 3) { ok = false; cout << "FAIL 778 ex1\n"; } }
    { vector<vector<int>> g = {{0,1,2,3,4},{24,23,22,21,5},{12,13,14,15,16},{11,17,18,19,20},{10,9,8,7,6}}; if (Solution().swimInWater(g) != 16) { ok = false; cout << "FAIL 778 ex2\n"; } }
    mt19937 rng(1);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 6 + 1; vector<int> p(n * n); iota(p.begin(), p.end(), 0); shuffle(p.begin(), p.end(), rng);
        vector<vector<int>> g(n, vector<int>(n)); for (int i = 0; i < n * n; i++) g[i / n][i % n] = p[i];
        if (Solution().swimInWater(g) != brute(g)) { ok = false; cout << "FAIL 778 brute\n"; }
    }
    if (ok) cout << "OK 778\n";
}
