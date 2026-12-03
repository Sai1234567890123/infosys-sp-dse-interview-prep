// LC 1895 Largest Magic Square
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int largestMagicSquare(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        // rowPre[i][j] = sum of grid[i][0..j-1], colPre[i][j] = sum of grid[0..i-1][j]
        vector<vector<long long>> rowPre(m, vector<long long>(n + 1, 0)), colPre(m + 1, vector<long long>(n, 0));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                rowPre[i][j + 1] = rowPre[i][j] + grid[i][j];
                colPre[i + 1][j] = colPre[i][j] + grid[i][j];
            }
        auto magic = [&](int r, int c, int k) {          // k x k square with top-left (r, c)
            long long target = rowPre[r][c + k] - rowPre[r][c];
            for (int i = r; i < r + k; i++)
                if (rowPre[i][c + k] - rowPre[i][c] != target) return false;
            for (int j = c; j < c + k; j++)
                if (colPre[r + k][j] - colPre[r][j] != target) return false;
            long long d1 = 0, d2 = 0;
            for (int t = 0; t < k; t++) { d1 += grid[r + t][c + t]; d2 += grid[r + t][c + k - 1 - t]; }
            return d1 == target && d2 == target;
        };
        for (int k = min(m, n); k >= 2; k--)             // try big sizes first, stop at the first hit
            for (int r = 0; r + k <= m; r++)
                for (int c = 0; c + k <= n; c++)
                    if (magic(r, c, k)) return k;
        return 1;                                        // every 1x1 square is magic
    }
};
// ---- tests ----
int brute(vector<vector<int>> g) {
    int m = g.size(), n = g[0].size(), best = 1;
    for (int k = 2; k <= min(m, n); k++) for (int r = 0; r + k <= m; r++) for (int c = 0; c + k <= n; c++) {
        set<long long> sums;
        for (int i = 0; i < k; i++) { long long s = 0; for (int j = 0; j < k; j++) s += g[r + i][c + j]; sums.insert(s); }
        for (int j = 0; j < k; j++) { long long s = 0; for (int i = 0; i < k; i++) s += g[r + i][c + j]; sums.insert(s); }
        long long a = 0, b = 0; for (int t = 0; t < k; t++) { a += g[r + t][c + t]; b += g[r + t][c + k - 1 - t]; }
        sums.insert(a); sums.insert(b);
        if (sums.size() == 1) best = max(best, k);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{7,1,4,5,6},{2,5,1,6,4},{1,5,4,3,2},{1,2,7,3,4}}; ok &= Solution().largestMagicSquare(g) == 3; }
    { vector<vector<int>> g{{5,1,3,1},{9,3,3,1},{1,3,3,8}}; ok &= Solution().largestMagicSquare(g) == 2; }
    mt19937 rng(13);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5, V = 1 + rng() % 3;
        vector<vector<int>> g(m, vector<int>(n)); for (auto& r : g) for (auto& x : r) x = 1 + rng() % V;
        if (Solution().largestMagicSquare(g) != brute(g)) ok = false;
    }
    cout << (ok ? "OK 1895" : "FAIL 1895") << "\n";
}
