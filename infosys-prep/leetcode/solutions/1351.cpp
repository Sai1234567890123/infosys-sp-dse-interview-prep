// LC 1351 Count Negative Numbers in a Sorted Matrix
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countNegatives(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        int r = m - 1, c = 0, cnt = 0;     // start bottom-left
        while (r >= 0 && c < n) {
            if (grid[r][c] < 0) {          // whole rest of this row (to the right) is negative
                cnt += n - c;
                r--;                       // move up a row
            } else c++;                    // move right toward the negatives
        }
        return cnt;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<vector<vector<int>>> in = {{{4,3,2,-1},{3,2,1,-1},{1,1,-1,-2},{-1,-1,-2,-3}},{{3,2},{1,0}}}; vector<int> out = {8,0};
    for (int i = 0; i < 2; i++) if (Solution().countNegatives(in[i]) != out[i]) { ok = false; cout << "FAIL 1351 ex" << i + 1 << "\n"; }
    mt19937 rng(19);
    for (int it = 0; it < 300 && ok; it++) { // random matrix sorted non-increasing in rows and columns
        int m = rng() % 5 + 1, n = rng() % 5 + 1; vector<vector<int>> g(m, vector<int>(n));
        for (int i = m - 1; i >= 0; i--) for (int j = n - 1; j >= 0; j--) {
            int base = -5; if (i + 1 < m) base = max(base, g[i + 1][j]); if (j + 1 < n) base = max(base, g[i][j + 1]);
            g[i][j] = base + rng() % 3; }
        int b = 0; for (auto& row : g) for (int x : row) b += x < 0;
        if (Solution().countNegatives(g) != b) { ok = false; cout << "FAIL 1351 brute\n"; }
    }
    if (ok) cout << "OK 1351\n";
}
