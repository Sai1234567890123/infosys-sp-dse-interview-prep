// LC 2466 Count Ways To Build Good Strings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countGoodStrings(int low, int high, int zero, int one) {
        const int MOD = 1e9 + 7;
        vector<int> dp(high + 1, 0);   // dp[len] = number of strings of exactly this length
        dp[0] = 1;
        int ans = 0;
        for (int len = 1; len <= high; len++) {
            if (len >= zero) dp[len] = (dp[len] + dp[len - zero]) % MOD;   // last block was zeros
            if (len >= one)  dp[len] = (dp[len] + dp[len - one]) % MOD;    // last block was ones
            if (len >= low) ans = (ans + dp[len]) % MOD;
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int l, int h, int z, int o, long long exp) { int r = Solution().countGoodStrings(l, h, z, o); if (r != exp) { ok = false; printf("FAIL 2466 got %d exp %lld\n", r, exp); } };
    chk(3, 3, 1, 1, 8); chk(2, 3, 1, 2, 5);
    mt19937 rng(2);
    for (int t = 0; t < 300; t++) {
        int low = rng() % 12 + 1, high = low + rng() % 6, zero = rng() % low + 1, one = rng() % low + 1;
        // brute: count block sequences by recursion
        function<long long(int)> go = [&](int len) -> long long { if (len > high) return 0; return (len >= low) + go(len + zero) + go(len + one); };
        chk(low, high, zero, one, go(0));
    }
    if (ok) puts("OK 2466");
}
