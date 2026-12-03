// LC 3070 Count Submatrices with Top-Left Element and Sum Less Than k
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countSubmatrices(vector<vector<int>>& grid, int k) {
        int m = grid.size(), n = grid[0].size(), cnt = 0;
        // P[i][j] = sum of grid[0..i][0..j]; a submatrix holding (0,0) is exactly such a prefix rectangle
        vector<vector<long long>> P(m + 1, vector<long long>(n + 1, 0));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                P[i + 1][j + 1] = grid[i][j] + P[i][j + 1] + P[i + 1][j] - P[i][j];
                if (P[i + 1][j + 1] <= k) cnt++;
            }
        return cnt;
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& g, int k) {
    int m = g.size(), n = g[0].size(), c = 0;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) { long long s = 0; for (int a = 0; a <= i; a++) for (int b = 0; b <= j; b++) s += g[a][b]; if (s <= k) c++; }
    return c;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{7,6,3},{6,6,1}}; ok &= Solution().countSubmatrices(g, 18) == 4; }
    { vector<vector<int>> g{{7,2,9},{1,5,0},{2,6,6}}; ok &= Solution().countSubmatrices(g, 20) == 6; }
    mt19937 rng(41);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6, k = 1 + rng() % 60; vector<vector<int>> g(m, vector<int>(n)); for (auto &r : g) for (auto &x : r) x = rng() % 10;
        if (Solution().countSubmatrices(g, k) != brute(g, k)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3070" : "FAIL 3070") << "\n";
}
