// LC 3546 Equal Sum Grid Partition I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canPartitionGrid(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<long long> rowSum(m, 0), colSum(n, 0);
        long long total = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) { rowSum[i] += grid[i][j]; colSum[j] += grid[i][j]; total += grid[i][j]; }
        if (total % 2) return false;               // odd total can never split evenly
        long long run = 0;
        for (int i = 0; i + 1 < m; i++) {          // horizontal cut below row i (both parts non-empty)
            run += rowSum[i];
            if (run * 2 == total) return true;
        }
        run = 0;
        for (int j = 0; j + 1 < n; j++) {          // vertical cut right of column j
            run += colSum[j];
            if (run * 2 == total) return true;
        }
        return false;
    }
};
// ---- tests ----
bool brute(const vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size();
    for (int c = 1; c < m; c++) { long long a = 0, b = 0; for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) (i < c ? a : b) += g[i][j]; if (a == b) return true; }
    for (int c = 1; c < n; c++) { long long a = 0, b = 0; for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) (j < c ? a : b) += g[i][j]; if (a == b) return true; }
    return false;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{1,4},{2,3}}; ok &= Solution().canPartitionGrid(g) == true; }
    { vector<vector<int>> g{{1,3},{2,4}}; ok &= Solution().canPartitionGrid(g) == false; }
    mt19937 rng(157);
    for (int it = 0; it < 500 && ok; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5; if (m * n < 2) continue;
        vector<vector<int>> g(m, vector<int>(n)); for (auto &r : g) for (auto &x : r) x = 1 + rng() % 4;
        if (Solution().canPartitionGrid(g) != brute(g)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3546" : "FAIL 3546") << "\n";
}
