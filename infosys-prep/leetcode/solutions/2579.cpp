// LC 2579 Count Total Number of Colored Cells
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long coloredCells(int n) {
        // minute k (k >= 2) adds a diamond ring of 4*(k-1) cells:
        // 1 + 4*(1 + 2 + ... + (n-1)) = 1 + 2*n*(n-1)
        long long m = n;
        return 1 + 2 * m * (m - 1);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().coloredCells(1) == 1;
    ok &= Solution().coloredCells(2) == 5;
    // brute: simulate the coloring on a grid
    int S = 101, C = 50; vector<vector<char>> g(S, vector<char>(S, 0)); g[C][C] = 1; long long cnt = 1;
    for (int n = 1; n <= 40 && ok; n++) {
        if (n > 1) {
            auto h = g;
            for (int r = 1; r + 1 < S; r++) for (int c = 1; c + 1 < S; c++)
                if (!g[r][c] && (g[r - 1][c] || g[r + 1][c] || g[r][c - 1] || g[r][c + 1])) { h[r][c] = 1; cnt++; }
            g = h;
        }
        if (Solution().coloredCells(n) != cnt) ok = false;
    }
    ok &= Solution().coloredCells(100000) == 1 + 2LL * 100000 * 99999;
    cout << (ok ? "OK 2579" : "FAIL 2579") << "\n";
}
