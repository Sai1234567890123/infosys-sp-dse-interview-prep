// LC 3239 Minimum Number of Flips to Make Binary Grid Palindromic I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minFlips(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        int rowFlips = 0, colFlips = 0;
        // each mirrored pair that differs needs exactly one flip; pairs are independent
        for (int i = 0; i < m; i++)
            for (int l = 0, r = n - 1; l < r; l++, r--) rowFlips += grid[i][l] != grid[i][r];
        for (int j = 0; j < n; j++)
            for (int t = 0, b = m - 1; t < b; t++, b--) colFlips += grid[t][j] != grid[b][j];
        return min(rowFlips, colFlips);      // choose the cheaper target: all rows or all columns
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g) {   // try every set of flipped cells
    int m = g.size(), n = g[0].size(), C = m * n, best = INT_MAX;
    for (int mask = 0; mask < (1 << C); mask++) {
        int f = __builtin_popcount(mask); if (f >= best) continue;
        vector<vector<int>> h = g; for (int c = 0; c < C; c++) if (mask >> c & 1) h[c / n][c % n] ^= 1;
        bool rows = true, cols = true;
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) { if (h[i][j] != h[i][n - 1 - j]) rows = false; if (h[i][j] != h[m - 1 - i][j]) cols = false; }
        if (rows || cols) best = f;
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> g, int exp) { int r = Solution().minFlips(g); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk({{1,0,0},{0,0,0},{0,0,1}}, 2);
    chk({{0,1},{0,1},{0,0}}, 1);
    chk({{1},{0}}, 0);
    mt19937 rng(179);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 4, n = 1 + rng() % 4; if (m * n > 12) continue;
        vector<vector<int>> g(m, vector<int>(n)); for (auto &r : g) for (auto &x : r) x = rng() % 2;
        chk(g, brute(g));
    }
    cout << (ok ? "OK 3239" : "FAIL 3239") << "\n";
}
