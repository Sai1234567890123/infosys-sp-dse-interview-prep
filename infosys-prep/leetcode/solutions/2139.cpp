// LC 2139 Minimum Moves to Reach Target Score
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minMoves(int target, int maxDoubles) {
        int moves = 0;
        // work backwards from target to 1: halve when possible (largest saving), else subtract 1
        while (target > 1 && maxDoubles > 0) {
            if (target % 2 == 1) target--;
            else { target /= 2; maxDoubles--; }
            moves++;
        }
        return moves + (target - 1);   // no doubles left: only decrements remain
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int t, int d, int exp) { int r = Solution().minMoves(t, d); if (r != exp) { ok = false; printf("FAIL 2139 %d %d got %d exp %d\n", t, d, r, exp); } };
    chk(5, 0, 4); chk(19, 2, 7); chk(10, 4, 4);
    // brute: dp[d][x] = min moves from 1 to x using at most d doubles
    const int M = 200, D = 8;
    vector<vector<int>> dp(D + 1, vector<int>(M + 1, 1e9));
    for (int d = 0; d <= D; d++) { dp[d][1] = 0;
        for (int x = 2; x <= M; x++) { dp[d][x] = dp[d][x - 1] + 1; if (d > 0 && x % 2 == 0) dp[d][x] = min(dp[d][x], dp[d - 1][x / 2] + 1); } }
    for (int d = 0; d <= D; d++) for (int x = 1; x <= M; x++) chk(x, d, dp[d][x]);
    if (ok) puts("OK 2139");
}
