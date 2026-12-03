// LC 1269 Number of Ways to Stay in the Same Place After Some Steps
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numWays(int steps, int arrLen) {
        const int MOD = 1e9 + 7;
        // positions beyond steps/2 can never come back to 0 in time, so cap the array length
        int len = min(arrLen, steps / 2 + 1);
        vector<int> dp(len, 0), nd(len);
        dp[0] = 1;   // dp[p] = ways to be at p after the current number of steps
        for (int s = 0; s < steps; s++) {
            for (int p = 0; p < len; p++) {
                long long v = dp[p];                     // stay
                if (p > 0) v += dp[p - 1];               // came from the left
                if (p + 1 < len) v += dp[p + 1];         // came from the right
                nd[p] = v % MOD;
            }
            swap(dp, nd);
        }
        return dp[0];
    }
};
// ---- tests ----
long long brute(int steps, int len, int p) { if (p < 0 || p >= len) return 0; if (steps == 0) return p == 0; return brute(steps - 1, len, p) + brute(steps - 1, len, p - 1) + brute(steps - 1, len, p + 1); }
int main() {
    bool ok = true;
    auto chk = [&](int s, int a, long long exp) { int r = Solution().numWays(s, a); if (r != exp) { ok = false; printf("FAIL 1269 s=%d a=%d got %d exp %lld\n", s, a, r, exp); } };
    chk(3, 2, 4); chk(2, 4, 2); chk(4, 2, 8);
    for (int s = 1; s <= 12; s++) for (int a = 1; a <= 8; a++) chk(s, a, brute(s, a, 0));
    Solution().numWays(500, 1000000);   // max size runs quickly thanks to the cap
    if (ok) puts("OK 1269");
}
