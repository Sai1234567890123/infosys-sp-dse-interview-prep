// LC 3393 Count Paths With the Given XOR Value
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countPathsWithXorValue(vector<vector<int>>& grid, int k) {
        const int MOD = 1e9 + 7;
        int m = grid.size(), n = grid[0].size();
        // values < 16, so any XOR of them is < 16: dp[i][j][x] = #paths to (i,j) with XOR x
        vector<vector<array<int,16>>> dp(m, vector<array<int,16>>(n));
        for (auto& row : dp) for (auto& a : row) a.fill(0);
        dp[0][0][grid[0][0]] = 1;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                for (int x = 0; x < 16; x++) {
                    long long ways = 0;
                    int prev = x ^ grid[i][j];                 // XOR before stepping onto (i,j)
                    if (i > 0) ways += dp[i - 1][j][prev];
                    if (j > 0) ways += dp[i][j - 1][prev];
                    if (i > 0 || j > 0) dp[i][j][x] = ways % MOD;
                }
        return dp[m - 1][n - 1][k];
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g, int k, int i = 0, int j = 0, int x = 0) {
    int m = g.size(), n = g[0].size(); x ^= g[i][j];
    if (i == m - 1 && j == n - 1) return x == k;
    int c = 0; if (i + 1 < m) c += brute(g, k, i + 1, j, x); if (j + 1 < n) c += brute(g, k, i, j + 1, x); return c;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{2,1,5},{7,10,0},{12,6,4}}; ok &= Solution().countPathsWithXorValue(g, 11) == 3; }
    { vector<vector<int>> g{{1,3,3,3},{0,3,3,2},{3,0,1,1}}; ok &= Solution().countPathsWithXorValue(g, 2) == 5; }
    { vector<vector<int>> g{{1,1,1,2},{3,0,3,2},{3,0,2,2}}; ok &= Solution().countPathsWithXorValue(g, 10) == 0; }
    mt19937 rng(79);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6; vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (auto& x : r) x = rng() % 16;
        int k = rng() % 16;
        if (Solution().countPathsWithXorValue(g, k) != brute(g, k)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3393" : "FAIL 3393") << "\n";
}
