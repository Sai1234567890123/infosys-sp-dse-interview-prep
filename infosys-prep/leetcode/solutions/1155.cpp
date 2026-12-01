// LC 1155 Number of Dice Rolls With Target Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numRollsToTarget(int n, int k, int target) {
        const int MOD = 1e9 + 7;
        vector<long long> dp(target + 1, 0);   // dp[s] = ways for the dice so far to sum to s
        dp[0] = 1;
        for (int d = 1; d <= n; d++) {
            vector<long long> nd(target + 1, 0);
            for (int s = 0; s <= target; s++) {
                if (!dp[s]) continue;
                for (int f = 1; f <= k && s + f <= target; f++)   // next die shows f
                    nd[s + f] = (nd[s + f] + dp[s]) % MOD;
            }
            dp = nd;
        }
        return dp[target];
    }
};
// ---- tests ----
int brute(int n, int k, int t) { if (n == 0) return t == 0; int r = 0; for (int f = 1; f <= k; f++) if (t - f >= 0) r += brute(n - 1, k, t - f); return r; }
int main() {
    bool ok = true;
    ok &= Solution().numRollsToTarget(1, 6, 3) == 1;
    ok &= Solution().numRollsToTarget(2, 6, 7) == 6;
    ok &= Solution().numRollsToTarget(30, 30, 500) == 222616187;
    mt19937 rng(1155);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 5, k = 1 + rng() % 6, t = 1 + rng() % 25;
        if (Solution().numRollsToTarget(n, k, t) != brute(n, k, t)) ok = false;
    }
    cout << (ok ? "OK 1155" : "FAIL 1155") << "\n";
}
