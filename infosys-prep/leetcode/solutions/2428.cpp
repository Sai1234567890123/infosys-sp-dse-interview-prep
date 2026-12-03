// LC 2428 Maximum Sum of an Hourglass
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSum(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size(), best = 0;
        // (i, j) is the top-left corner of the 3x3 box that holds the hourglass
        for (int i = 0; i + 2 < m; i++)
            for (int j = 0; j + 2 < n; j++) {
                int s = grid[i][j] + grid[i][j + 1] + grid[i][j + 2]     // top row
                      + grid[i + 1][j + 1]                                 // middle cell only
                      + grid[i + 2][j] + grid[i + 2][j + 1] + grid[i + 2][j + 2];  // bottom row
                best = max(best, s);
            }
        return best;   // max is at most 7 * 1e6, fits in int
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g) {   // 3x3 box sum minus the two middle-row side cells
    int best = -1;
    for (int i = 0; i + 2 < (int)g.size(); i++)
        for (int j = 0; j + 2 < (int)g[0].size(); j++) {
            int s = 0;
            for (int a = 0; a < 3; a++) for (int b = 0; b < 3; b++) s += g[i + a][j + b];
            s -= g[i + 1][j] + g[i + 1][j + 2];
            best = max(best, s);
        }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{6,2,1,3},{4,2,1,5},{9,2,8,7},{4,1,2,9}}; ok &= Solution().maxSum(g) == 30; }
    { vector<vector<int>> g{{1,2,3},{4,5,6},{7,8,9}}; ok &= Solution().maxSum(g) == 35; }
    mt19937 rng(7);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 3 + rng() % 5, n = 3 + rng() % 5;
        vector<vector<int>> g(m, vector<int>(n));
        for (auto &r : g) for (auto &x : r) x = rng() % 1000001;
        if (Solution().maxSum(g) != brute(g)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2428" : "FAIL 2428") << "\n";
}
