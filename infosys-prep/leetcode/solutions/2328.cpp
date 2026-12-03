// LC 2328 Number of Increasing Paths in a Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countPaths(vector<vector<int>>& grid) {
        const long long MOD = 1e9 + 7;
        int m = grid.size(), n = grid[0].size();
        // process cells from the largest value down: a strictly increasing path from (r,c)
        // only moves to bigger neighbours, whose counts are then already final
        vector<int> cells(m * n);
        iota(cells.begin(), cells.end(), 0);
        sort(cells.begin(), cells.end(), [&](int a, int b) { return grid[a / n][a % n] > grid[b / n][b % n]; });
        vector<long long> dp(m * n, 1);              // dp = paths starting at this cell (itself counts)
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        long long total = 0;
        for (int id : cells) {
            int r = id / n, c = id % n;
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= m || nc < 0 || nc >= n) continue;
                if (grid[nr][nc] > grid[r][c]) dp[id] = (dp[id] + dp[nr * n + nc]) % MOD;
            }
            total = (total + dp[id]) % MOD;
        }
        return total;
    }
};
// ---- tests ----
long long brute(vector<vector<int>>& g) { // enumerate every increasing path by DFS
    int m = g.size(), n = g[0].size(); long long cnt = 0;
    function<void(int, int)> dfs = [&](int r, int c) {
        cnt++;
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        for (int d = 0; d < 4; d++) { int a = r + dr[d], b = c + dc[d]; if (a >= 0 && a < m && b >= 0 && b < n && g[a][b] > g[r][c]) dfs(a, b); }
    };
    for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) dfs(r, c);
    return cnt;
}
int main() {
    bool ok = true;
    {
        vector<vector<int>> g = {{1,1},{3,4}};
        if (Solution().countPaths(g) != 8) { ok = false; cout << "FAIL 2328 ex1\n"; }
    }
    {
        vector<vector<int>> g = {{1},{2}};
        if (Solution().countPaths(g) != 3) { ok = false; cout << "FAIL 2328 ex2\n"; }
    }
    mt19937 rng(13);
    for (int t = 0; t < 300 && ok; t++) {
        int m = rng() % 4 + 1, n = rng() % 4 + 1; vector<vector<int>> g(m, vector<int>(n));
        for (auto& row : g) for (auto& x : row) x = rng() % 10 + 1;
        if (Solution().countPaths(g) != brute(g)) { ok = false; cout << "FAIL 2328 brute\n"; }
    }
    if (ok) cout << "OK 2328\n";
}
