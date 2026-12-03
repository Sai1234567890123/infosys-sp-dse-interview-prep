// LC 3071 Minimum Operations to Write the Letter Y on a Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumOperationsToWriteY(vector<vector<int>>& grid) {
        int n = grid.size(), m = n / 2;
        int inY[3] = {0}, outY[3] = {0};
        for (int r = 0; r < n; r++)
            for (int c = 0; c < n; c++) {
                // upper half: the two diagonals; lower half: the middle column
                bool y = (r <= m && (c == r || c == n - 1 - r)) || (r >= m && c == m);
                (y ? inY : outY)[grid[r][c]]++;
            }
        int totalIn = 0, totalOut = 0;
        for (int v = 0; v < 3; v++) { totalIn += inY[v]; totalOut += outY[v]; }
        int best = INT_MAX;
        for (int a = 0; a < 3; a++)          // value used for the Y
            for (int b = 0; b < 3; b++)      // value used for everything else
                if (a != b) best = min(best, (totalIn - inY[a]) + (totalOut - outY[b]));
        return best;
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& g) {
    int n = g.size(); vector<vector<int>> y(n, vector<int>(n, 0));
    for (int i = 0; i <= n / 2; i++) { y[i][i] = 1; y[i][n-1-i] = 1; }   // draw the two arms
    for (int i = n / 2; i < n; i++) y[i][n/2] = 1;                     // draw the stem
    int best = INT_MAX;
    for (int a = 0; a < 3; a++) for (int b = 0; b < 3; b++) if (a != b) {
        int ops = 0;
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) ops += g[i][j] != (y[i][j] ? a : b);
        best = min(best, ops);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{1,2,2},{1,1,0},{0,1,0}}; ok &= Solution().minimumOperationsToWriteY(g) == 3; }
    { vector<vector<int>> g{{0,1,0,1,0},{2,1,0,1,2},{2,2,2,0,1},{2,2,2,2,2},{2,1,2,2,2}}; ok &= Solution().minimumOperationsToWriteY(g) == 12; }
    mt19937 rng(6);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 3 + 2 * (rng() % 4); vector<vector<int>> g(n, vector<int>(n));
        for (auto &r : g) for (auto &x : r) x = rng() % 3;
        if (Solution().minimumOperationsToWriteY(g) != brute(g)) ok = false;
    }
    cout << (ok ? "OK 3071" : "FAIL 3071") << "\n";
}
