// LC 3240 Minimum Number of Flips to Make Binary Grid Palindromic II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minFlips(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size(), ans = 0;
        // 1) groups of 4 mirror cells: all must be equal, and they add 0 or 4 ones (fine for %4)
        for (int i = 0; i < m / 2; i++)
            for (int j = 0; j < n / 2; j++) {
                int ones = grid[i][j] + grid[i][n - 1 - j] + grid[m - 1 - i][j] + grid[m - 1 - i][n - 1 - j];
                ans += min(ones, 4 - ones);
            }
        // 2) centre cell (both odd) adds 1 if it is 1, so it must become 0
        if (m % 2 && n % 2) ans += grid[m / 2][n / 2];
        // 3) mirror pairs on the middle row / middle column: each adds 0 or 2 ones
        int diff = 0, pairs11 = 0;
        if (m % 2) for (int j = 0; j < n / 2; j++) {
            int a = grid[m / 2][j], b = grid[m / 2][n - 1 - j];
            if (a != b) diff++; else if (a == 1) pairs11++;
        }
        if (n % 2) for (int i = 0; i < m / 2; i++) {
            int a = grid[i][n / 2], b = grid[m - 1 - i][n / 2];
            if (a != b) diff++; else if (a == 1) pairs11++;
        }
        // every mismatched pair costs 1; we need an even number of (1,1) pairs
        if (pairs11 % 2 == 0 || diff > 0) ans += diff;  // a mismatched pair can absorb the parity fix
        else ans += 2;                                  // else turn one (1,1) pair into (0,0)
        return ans;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size(), best = INT_MAX;
    for (int mask = 0; mask < (1 << (m * n)); mask++) {
        auto b = [&](int i, int j) { return mask >> (i * n + j) & 1; };
        bool okk = __builtin_popcount(mask) % 4 == 0;
        for (int i = 0; i < m && okk; i++) for (int j = 0; j < n; j++) if (b(i, j) != b(i, n - 1 - j) || b(i, j) != b(m - 1 - i, j)) { okk = false; break; }
        if (!okk) continue;
        int c = 0; for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) c += b(i, j) != g[i][j];
        best = min(best, c);
    }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<vector<int>>> in = {{{1,0,0},{0,1,0},{0,0,1}},{{0,1},{0,1},{0,0}},{{1},{1}}}; vector<int> out = {3,2,2};
    for (int i = 0; i < 3; i++) if (Solution().minFlips(in[i]) != out[i]) { ok = false; cout << "FAIL 3240 ex" << i + 1 << "\n"; }
    mt19937 rng(8);
    for (int t = 0; t < 400 && ok; t++) {
        int m = rng() % 4 + 1, n = rng() % 4 + 1; if (m * n > 14) { n = 3; m = 4; }
        vector<vector<int>> g(m, vector<int>(n)); for (auto& r : g) for (auto& x : r) x = rng() % 2;
        if (Solution().minFlips(g) != brute(g)) { ok = false; cout << "FAIL 3240 brute\n"; }
    }
    if (ok) cout << "OK 3240\n";
}
