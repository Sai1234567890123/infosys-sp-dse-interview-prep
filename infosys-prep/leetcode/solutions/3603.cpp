// LC 3603 Minimum Cost Path with Alternating Directions II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minCost(int m, int n, vector<vector<int>>& waitCost) {
        // Every move is followed by one wait on the cell we land on, except after reaching the end.
        // So cost of a cell on the path = entry (i+1)(j+1) + waitCost (start: entry only).
        vector<long long> dp(n, LLONG_MAX);          // dp[j] = best cost to stand on (i, j) after waiting
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                long long enter = (long long)(i + 1) * (j + 1);
                if (i == 0 && j == 0) { dp[j] = enter; continue; }  // start: no wait paid
                long long best = dp[j];                              // from above (old dp[j])
                if (j > 0) best = min(best, dp[j - 1]);              // from the left
                dp[j] = best + enter + waitCost[i][j];
            }
        return dp[n - 1] - waitCost[m - 1][n - 1];  // no wait needed at the destination
    }
};
// ---- tests ----
long long brute(int m, int n, vector<vector<int>>& w, int i, int j) {
    long long here = (long long)(i + 1) * (j + 1);
    if (i == m - 1 && j == n - 1) return here;
    long long wait = (i == 0 && j == 0) ? 0 : w[i][j];
    long long best = LLONG_MAX;
    if (i + 1 < m) best = min(best, brute(m, n, w, i + 1, j));
    if (j + 1 < n) best = min(best, brute(m, n, w, i, j + 1));
    return here + wait + best;
}
int main() {
    bool good = true;
    auto check = [&](int m, int n, vector<vector<int>> w, long long exp) {
        long long got = Solution().minCost(m, n, w);
        if (got != exp) { good = false; printf("FAIL 3603 got %lld exp %lld\n", got, exp); }
    };
    check(1, 2, {{1,2}}, 3);
    check(2, 2, {{3,5},{2,4}}, 9);
    check(2, 3, {{6,1,4},{3,2,5}}, 16);
    mt19937 rng(48);
    for (int t = 0; t < 400 && good; t++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5;
        if (m * n < 2) n = 2;
        vector<vector<int>> w(m, vector<int>(n));
        for (auto& r : w) for (auto& x : r) x = rng() % 20;
        check(m, n, w, brute(m, n, w, 0, 0));
    }
    if (good) puts("OK 3603");
}
