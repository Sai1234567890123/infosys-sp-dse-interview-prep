// LC 1594 Maximum Non Negative Product in a Matrix
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxProductPath(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        // keep both the largest and the smallest product: a negative cell swaps their roles
        vector<vector<long long>> mx(m, vector<long long>(n)), mn(m, vector<long long>(n));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                long long v = grid[i][j];
                if (i == 0 && j == 0) { mx[i][j] = mn[i][j] = v; continue; }
                long long hi = LLONG_MIN, lo = LLONG_MAX;
                if (i > 0) { hi = max(hi, mx[i - 1][j]); lo = min(lo, mn[i - 1][j]); }
                if (j > 0) { hi = max(hi, mx[i][j - 1]); lo = min(lo, mn[i][j - 1]); }
                mx[i][j] = max(hi * v, lo * v);
                mn[i][j] = min(hi * v, lo * v);
            }
        long long best = mx[m - 1][n - 1];          // |product| <= 4^29 fits in long long
        return best < 0 ? -1 : (int)(best % 1000000007);
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size(); long long best = -1;
    for (int mask = 0; mask < (1 << (m + n - 2)); mask++) {
        if (__builtin_popcount(mask) != m - 1) continue;
        int r = 0, c = 0; long long p = g[0][0];
        for (int s = 0; s < m + n - 2; s++) { if (mask >> s & 1) r++; else c++; p *= g[r][c]; }
        best = max(best, p);
    }
    return best < 0 ? -1 : (int)(best % 1000000007);
}
int main() {
    bool ok = true;
    vector<vector<vector<int>>> in = {{{-1,-2,-3},{-2,-3,-3},{-3,-3,-2}},{{1,-2,1},{1,-2,1},{3,-4,1}},{{1,3},{0,-4}}}; vector<int> out = {-1,8,0};
    for (int i = 0; i < 3; i++) if (Solution().maxProductPath(in[i]) != out[i]) { ok = false; cout << "FAIL 1594 ex" << i + 1 << "\n"; }
    mt19937 rng(1594);
    for (int it = 0; it < 400 && ok; it++) {
        int m = rng() % 8 + 1, n = rng() % 8 + 1; vector<vector<int>> g(m, vector<int>(n));
        for (auto& row : g) for (auto& x : row) x = (int)(rng() % 9) - 4;
        if (Solution().maxProductPath(g) != brute(g)) { ok = false; cout << "FAIL 1594 brute\n"; }
    }
    if (ok) cout << "OK 1594\n";
}
