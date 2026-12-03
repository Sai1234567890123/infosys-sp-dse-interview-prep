// LC 2245 Maximum Trailing Zeros in a Cornered Path
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxTrailingZeros(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        auto cnt = [](int x, int p) { int c = 0; while (x % p == 0) { x /= p; c++; } return c; };
        // trailing zeros of a product = min(total factors of 2, total factors of 5)
        // row[i][j+1] = factors in grid[i][0..j]; col[i+1][j] = factors in grid[0..i][j]
        vector<vector<array<int,2>>> row(m, vector<array<int,2>>(n + 1, {0, 0})),
                                     col(m + 1, vector<array<int,2>>(n, {0, 0}));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                int c2 = cnt(grid[i][j], 2), c5 = cnt(grid[i][j], 5);
                row[i][j + 1] = {row[i][j][0] + c2, row[i][j][1] + c5};
                col[i + 1][j] = {col[i][j][0] + c2, col[i][j][1] + c5};
            }
        int best = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                // arms from corner (i,j) going to the border; the corner sits in the horizontal arm
                array<int,2> left = row[i][j + 1], right = {row[i][n][0] - row[i][j][0], row[i][n][1] - row[i][j][1]};
                array<int,2> up = col[i][j], down = {col[m][j][0] - col[i + 1][j][0], col[m][j][1] - col[i + 1][j][1]};
                for (auto& h : {left, right})
                    for (auto& v : {up, down})
                        best = max(best, min(h[0] + v[0], h[1] + v[1]));  // longer arms never hurt
            }
        return best;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size(), best = 0;
    auto cnt = [](int x, int p) { int c = 0; while (x % p == 0) { x /= p; c++; } return c; };
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++)
        for (int vd : {-1, 1}) for (int hd : {-1, 1})
            for (int a = 0; a < m; a++) for (int b = 0; b < n; b++) {
                int r2 = 0, r5 = 0, x = i, y = j; bool ok = true;
                r2 += cnt(g[i][j], 2); r5 += cnt(g[i][j], 5);
                for (int k = 1; k <= a && ok; k++) { x = i + vd * k; if (x < 0 || x >= m) ok = false; else { r2 += cnt(g[x][j], 2); r5 += cnt(g[x][j], 5); } }
                for (int k = 1; k <= b && ok; k++) { y = j + hd * k; if (y < 0 || y >= n) ok = false; else { r2 += cnt(g[i][y], 2); r5 += cnt(g[i][y], 5); } }
                if (ok) best = max(best, min(r2, r5));
            }
    return best;
}
int main() {
    bool good = true;
    auto check = [&](vector<vector<int>> g, int exp) {
        int got = Solution().maxTrailingZeros(g);
        if (got != exp) { good = false; printf("FAIL 2245 got %d exp %d\n", got, exp); }
    };
    check({{23,17,15,3,20},{8,1,20,27,11},{9,4,6,2,21},{40,9,1,10,6},{22,7,4,5,3}}, 3);
    check({{4,3,2},{7,6,1},{8,8,8}}, 0);
    mt19937 rng(48);
    int pick[] = {1, 2, 3, 4, 5, 8, 10, 16, 20, 25, 40, 125, 1000, 7};
    for (int t = 0; t < 300 && good; t++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5;
        vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (auto& x : r) x = pick[rng() % 14];
        check(g, brute(g));
    }
    if (good) puts("OK 2245");
}
