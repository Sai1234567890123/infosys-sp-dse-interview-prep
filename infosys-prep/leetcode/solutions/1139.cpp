// LC 1139 Largest 1-Bordered Square
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int largest1BorderedSquare(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        // left[i][j] = run of 1s ending at (i,j) going left; up[i][j] = run going up
        vector<vector<int>> left(m, vector<int>(n, 0)), up(m, vector<int>(n, 0));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (grid[i][j]) {
                    left[i][j] = (j ? left[i][j - 1] : 0) + 1;
                    up[i][j] = (i ? up[i - 1][j] : 0) + 1;
                }
        int best = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                // (i,j) is the bottom-right corner; try sides from largest possible down
                for (int k = min(left[i][j], up[i][j]); k > best; k--)
                    if (up[i][j - k + 1] >= k && left[i - k + 1][j] >= k) { best = k; break; }  // left side and top side
        return best * best;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size(), best = 0;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++)
        for (int k = 1; i + k <= m && j + k <= n; k++) {
            bool ok = true;
            for (int t = 0; t < k; t++) if (!g[i][j + t] || !g[i + k - 1][j + t] || !g[i + t][j] || !g[i + t][j + k - 1]) ok = false;
            if (ok) best = max(best, k * k);
        }
    return best;
}
int main() {
    bool good = true;
    auto check = [&](vector<vector<int>> g, int exp) {
        int got = Solution().largest1BorderedSquare(g);
        if (got != exp) { good = false; printf("FAIL 1139 got %d exp %d\n", got, exp); }
    };
    check({{1,1,1},{1,0,1},{1,1,1}}, 9);
    check({{1,1,0,0}}, 1);
    mt19937 rng(48);
    for (int t = 0; t < 400 && good; t++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6;
        vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (auto& x : r) x = rng() % 4 != 0;
        check(g, brute(g));
    }
    if (good) puts("OK 1139");
}
