// LC 2787 Ways to Express an Integer as Sum of Powers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfWays(int n, int x) {
        const int MOD = 1e9 + 7;
        vector<long long> dp(n + 1, 0);   // dp[s] = ways to make sum s with the bases used so far
        dp[0] = 1;
        for (int b = 1; ; b++) {
            long long p = 1;
            for (int i = 0; i < x; i++) p *= b;   // p = b^x
            if (p > n) break;
            for (int s = n; s >= p; s--)          // go downwards: each base used at most once (0/1 knapsack)
                dp[s] = (dp[s] + dp[s - p]) % MOD;
        }
        return dp[n];
    }
};
// ---- tests ----
int brute(int n, int x) {   // count subsets of bases by recursion
    function<int(int,int)> go = [&](int b, int rem) -> int {
        if (rem == 0) return 1;
        long long p = 1; for (int i = 0; i < x; i++) p *= b;
        if (p > rem) return 0;
        return go(b + 1, rem - p) + go(b + 1, rem);
    };
    return go(1, n);
}
int main() {
    bool ok = true;
    auto chk = [&](int n, int x, int exp) { int r = Solution().numberOfWays(n, x); if (r != exp) { ok = false; printf("FAIL 2787 n=%d x=%d got %d exp %d\n", n, x, r, exp); } };
    chk(10, 2, 1); chk(4, 1, 2);
    mt19937 rng(1);
    for (int t = 0; t < 300; t++) { int n = rng() % 60 + 1, x = rng() % 5 + 1; chk(n, x, brute(n, x)); }
    if (ok) puts("OK 2787");
}
