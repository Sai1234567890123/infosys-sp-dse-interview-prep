// LC 1277 Count Square Submatrices with All Ones
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countSquares(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = matrix[0].size(), total = 0;
        vector<vector<int>> dp(m, vector<int>(n, 0)); // dp = side of largest all-1 square ending (bottom-right) here
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                if (matrix[i][j] == 0) continue;
                if (i == 0 || j == 0) dp[i][j] = 1;
                else dp[i][j] = 1 + min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
                total += dp[i][j];                    // squares of side 1..dp end at this cell
            }
        return total;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& a) {
    int m = a.size(), n = a[0].size(), c = 0;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++)
        for (int s = 1; i + s <= m && j + s <= n; s++) {
            bool ok = true;
            for (int x = i; x < i + s; x++) for (int y = j; y < j + s; y++) if (!a[x][y]) ok = false;
            c += ok;
        }
    return c;
}
int main() {
    bool good = true;
    auto check = [&](vector<vector<int>> g, int exp) {
        int got = Solution().countSquares(g);
        if (got != exp) { good = false; printf("FAIL 1277 got %d exp %d\n", got, exp); }
    };
    check({{0,1,1,1},{1,1,1,1},{0,1,1,1}}, 15);
    check({{1,0,1},{1,1,0},{1,1,0}}, 7);
    mt19937 rng(48);
    for (int t = 0; t < 400 && good; t++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6;
        vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (auto& x : r) x = rng() % 5 != 0;
        check(g, brute(g));
    }
    if (good) puts("OK 1277");
}
