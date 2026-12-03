// LC 2435 Paths in Matrix Whose Sum Is Divisible by K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfPaths(vector<vector<int>>& grid, int k) {
        const int MOD = 1e9 + 7;
        int m = grid.size(), n = grid[0].size();
        // dp[j][r] = number of paths to (current row, j) whose sum % k == r (one row kept at a time)
        vector<vector<int>> dp(n, vector<int>(k, 0));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                vector<int> cur(k, 0);
                int g = grid[i][j] % k;
                if (i == 0 && j == 0) cur[g] = 1;
                for (int r = 0; r < k; r++) {
                    long long ways = 0;
                    if (i > 0) ways += dp[j][r];          // from above (old value of dp[j])
                    if (j > 0) ways += dp[j - 1][r];      // from the left (already updated this row)
                    if (ways) cur[(r + g) % k] = (cur[(r + g) % k] + ways) % MOD;
                }
                dp[j] = cur;
            }
        }
        return dp[n - 1][0];
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& g, int k) {
    int m = g.size(), n = g[0].size(), cnt = 0;
    function<void(int, int, int)> go = [&](int i, int j, int s) {
        s += g[i][j];
        if (i == m - 1 && j == n - 1) { if (s % k == 0) cnt++; return; }
        if (i + 1 < m) go(i + 1, j, s);
        if (j + 1 < n) go(i, j + 1, s);
    };
    go(0, 0, 0);
    return cnt;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{5,2,4},{3,0,5},{0,7,2}}; if (Solution().numberOfPaths(g, 3) != 2) ok = false; }
    { vector<vector<int>> g{{0,0}}; if (Solution().numberOfPaths(g, 5) != 1) ok = false; }
    { vector<vector<int>> g{{7,3,4,9},{2,3,6,2},{2,3,7,0}}; if (Solution().numberOfPaths(g, 1) != 10) ok = false; }
    mt19937 rng(53);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5, k = 1 + rng() % 7;
        vector<vector<int>> g(m, vector<int>(n)); for (auto &r : g) for (auto &x : r) x = rng() % 101;
        if (brute(g, k) != Solution().numberOfPaths(g, k)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2435" : "FAIL 2435") << "\n";
}
