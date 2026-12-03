// LC 221 Maximal Square
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximalSquare(vector<vector<char>>& matrix) {
        int m = matrix.size(), n = matrix[0].size(), best = 0;
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0)); // 1-indexed, row/col 0 are padding
        for (int i = 1; i <= m; i++)
            for (int j = 1; j <= n; j++)
                if (matrix[i - 1][j - 1] == '1') {
                    // a square of side s ends here only if up, left and diagonal each end one of side s-1
                    dp[i][j] = 1 + min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
                    best = max(best, dp[i][j]);
                }
        return best * best;                                  // area, not side
    }
};
// ---- tests ----
int brute(vector<vector<char>>& a) {
    int m = a.size(), n = a[0].size(), best = 0;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++)
        for (int s = 1; i + s <= m && j + s <= n; s++) {
            bool ok = true;
            for (int x = i; x < i + s; x++) for (int y = j; y < j + s; y++) if (a[x][y] != '1') ok = false;
            if (ok) best = max(best, s * s);
        }
    return best;
}
int main() {
    bool good = true;
    auto check = [&](vector<vector<char>> g, int exp) {
        int got = Solution().maximalSquare(g);
        if (got != exp) { good = false; printf("FAIL 221 got %d exp %d\n", got, exp); }
    };
    check({{'1','0','1','0','0'},{'1','0','1','1','1'},{'1','1','1','1','1'},{'1','0','0','1','0'}}, 4);
    check({{'0','1'},{'1','0'}}, 1);
    check({{'0'}}, 0);
    mt19937 rng(48);
    for (int t = 0; t < 400 && good; t++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6;
        vector<vector<char>> g(m, vector<char>(n));
        for (auto& r : g) for (auto& x : r) x = rng() % 5 ? '1' : '0';
        check(g, brute(g));
    }
    if (good) puts("OK 221");
}
