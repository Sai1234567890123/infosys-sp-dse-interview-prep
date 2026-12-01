// LC 1289 Minimum Falling Path Sum II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minFallingPathSum(vector<vector<int>>& grid) {
        int n = grid.size();
        // only the smallest and second-smallest of the previous row matter
        int min1 = 0, min2 = 0, idx1 = -1;           // before row 0: everything is 0
        for (int r = 0; r < n; r++) {
            int n1 = INT_MAX, n2 = INT_MAX, ni = -1;
            for (int c = 0; c < n; c++) {
                int v = grid[r][c] + (c == idx1 ? min2 : min1); // same column not allowed -> use second best
                if (v < n1) { n2 = n1; n1 = v; ni = c; }
                else if (v < n2) n2 = v;
            }
            min1 = n1; min2 = n2; idx1 = ni;
        }
        return min1;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g, int r, int prev) {
    int n = g.size(); if (r == n) return 0; int best = INT_MAX;
    for (int c = 0; c < n; c++) if (c != prev) best = min(best, g[r][c] + brute(g, r + 1, c));
    return best;
}
int main() {
    bool ok = true;
    vector<vector<vector<int>>> in = {{{1,2,3},{4,5,6},{7,8,9}},{{7}}}; vector<int> out = {13,7};
    for (int i = 0; i < 2; i++) if (Solution().minFallingPathSum(in[i]) != out[i]) { ok = false; cout << "FAIL 1289 ex" << i + 1 << "\n"; }
    mt19937 rng(7);
    for (int it = 0; it < 400 && ok; it++) {
        int n = rng() % 5 + 1; vector<vector<int>> g(n, vector<int>(n)); for (auto& row : g) for (auto& x : row) x = (int)(rng() % 21) - 10;
        if (Solution().minFallingPathSum(g) != brute(g, 0, -1)) { ok = false; cout << "FAIL 1289 brute\n"; }
    }
    if (ok) cout << "OK 1289\n";
}
