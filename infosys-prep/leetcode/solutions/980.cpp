// LC 980 Unique Paths III
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int m, n, need, paths;
    void dfs(vector<vector<int>>& g, int r, int c, int left) {
        if (r < 0 || c < 0 || r >= m || c >= n || g[r][c] == -1) return;   // wall, obstacle or visited
        if (g[r][c] == 2) { if (left == 0) paths++; return; }              // end: count only if all covered
        int saved = g[r][c];
        g[r][c] = -1;                                   // mark visited
        dfs(g, r + 1, c, left - 1); dfs(g, r - 1, c, left - 1);
        dfs(g, r, c + 1, left - 1); dfs(g, r, c - 1, left - 1);
        g[r][c] = saved;                                // backtrack
    }
public:
    int uniquePathsIII(vector<vector<int>>& grid) {
        m = grid.size(); n = grid[0].size(); need = 0; paths = 0;
        int sr = 0, sc = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                if (grid[i][j] != -1 && grid[i][j] != 2) need++;   // cells to step on before the end
                if (grid[i][j] == 1) { sr = i; sc = j; }
            }
        dfs(grid, sr, sc, need);
        return paths;
    }
};
// ---- tests ----
// brute: DP over (visited mask, current cell) counting Hamiltonian walks
long long brute(vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size(), N = m * n, full = 0, s = 0, e = 0;
    for (int i = 0; i < N; i++) { int v = g[i / n][i % n]; if (v != -1) full |= 1 << i; if (v == 1) s = i; if (v == 2) e = i; }
    vector<vector<long long>> dp(1 << N, vector<long long>(N, 0));
    dp[1 << s][s] = 1;
    for (int mask = 0; mask < (1 << N); mask++) for (int u = 0; u < N; u++) if (dp[mask][u] && u != e) {
        int r = u / n, c = u % n; int dr[4] = {1,-1,0,0}, dc[4] = {0,0,1,-1};
        for (int k = 0; k < 4; k++) { int a = r + dr[k], b = c + dc[k]; if (a < 0 || b < 0 || a >= m || b >= n) continue;
            int v = a * n + b; if (!(full >> v & 1) || (mask >> v & 1)) continue; dp[mask | 1 << v][v] += dp[mask][u]; }
    }
    return dp[full][e];
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{1,0,0,0},{0,0,0,0},{0,0,2,-1}}; ok &= Solution().uniquePathsIII(g) == 2; }
    { vector<vector<int>> g{{1,0,0,0},{0,0,0,0},{0,0,0,2}}; ok &= Solution().uniquePathsIII(g) == 4; }
    { vector<vector<int>> g{{0,1},{2,0}}; ok &= Solution().uniquePathsIII(g) == 0; }
    if (!ok) { cout << "FAIL 980 examples\n"; return 0; }
    mt19937 rng(89);
    for (int it = 0; it < 400; it++) {
        int m = 1 + rng() % 4, n = 1 + rng() % 4; if (m * n < 2) { n = 2; }
        vector<vector<int>> g(m, vector<int>(n)); for (auto& r : g) for (auto& x : r) x = (rng() % 5 == 0) ? -1 : 0;
        int s = rng() % (m * n), e; do { e = rng() % (m * n); } while (e == s);
        g[s / n][s % n] = 1; g[e / n][e % n] = 2;
        vector<vector<int>> h = g;
        if (Solution().uniquePathsIII(h) != brute(g)) { cout << "FAIL 980 brute\n"; return 0; }
    }
    cout << "OK 980\n";
}
