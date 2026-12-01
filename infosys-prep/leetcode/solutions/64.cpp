// LC 64 Minimum Path Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minPathSum(vector<vector<int>>& grid) {
        int R = grid.size(), C = grid[0].size();
        vector<int> dp(C, INT_MAX);                    // dp[c] = min cost to reach (current row, c)
        dp[0] = 0;
        for (int r = 0; r < R; r++)
            for (int c = 0; c < C; c++) {
                int from = dp[c];                      // from above (old value in this cell)
                if (c > 0) from = min(from, dp[c - 1]); // from the left (already updated)
                dp[c] = from + grid[r][c];
            }
        return dp[C - 1];
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g, int r, int c) {
    int R = g.size(), C = g[0].size(); if (r == R - 1 && c == C - 1) return g[r][c];
    int best = INT_MAX;
    if (r + 1 < R) best = min(best, brute(g, r + 1, c));
    if (c + 1 < C) best = min(best, brute(g, r, c + 1));
    return best + g[r][c];
}
int main() {
    bool ok = true;
    vector<vector<vector<int>>> in = {{{1,3,1},{1,5,1},{4,2,1}},{{1,2,3},{4,5,6}}}; vector<int> out = {7,12};
    for (int i = 0; i < 2; i++) if (Solution().minPathSum(in[i]) != out[i]) { ok = false; cout << "FAIL 64 ex" << i + 1 << "\n"; }
    mt19937 rng(8);
    for (int it = 0; it < 400 && ok; it++) {
        int R = rng() % 5 + 1, C = rng() % 5 + 1; vector<vector<int>> g(R, vector<int>(C)); for (auto& row : g) for (auto& x : row) x = rng() % 10;
        if (Solution().minPathSum(g) != brute(g, 0, 0)) { ok = false; cout << "FAIL 64 brute\n"; }
    }
    if (ok) cout << "OK 64\n";
}
