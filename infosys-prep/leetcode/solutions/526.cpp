// LC 526 Beautiful Arrangement
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countArrangement(int n) {
        // dp[mask] = ways to fill positions 1..popcount(mask) using exactly the numbers in mask
        vector<int> dp(1 << n, 0);
        dp[0] = 1;
        for (int mask = 0; mask < (1 << n); mask++) {
            if (!dp[mask]) continue;
            int pos = __builtin_popcount(mask) + 1;               // next position to fill
            for (int j = 0; j < n; j++) {
                int num = j + 1;
                if (!(mask >> j & 1) && (num % pos == 0 || pos % num == 0))
                    dp[mask | 1 << j] += dp[mask];
            }
        }
        return dp[(1 << n) - 1];
    }
};
// ---- tests ----
int brute(int n) {
    vector<int> p(n); iota(p.begin(), p.end(), 1); int c = 0;
    do { bool g = true; for (int i = 1; i <= n; i++) if (p[i-1] % i && i % p[i-1]) { g = false; break; } c += g; }
    while (next_permutation(p.begin(), p.end()));
    return c;
}
int main() {
    bool ok = true;
    ok &= Solution().countArrangement(2) == 2;
    ok &= Solution().countArrangement(1) == 1;
    if (!ok) { cout << "FAIL 526 examples\n"; return 0; }
    for (int n = 1; n <= 9; n++) if (Solution().countArrangement(n) != brute(n)) { cout << "FAIL 526 brute\n"; return 0; }
    ok &= Solution().countArrangement(15) == 24679;      // known value
    cout << (ok ? "OK 526\n" : "FAIL 526 n15\n");
}
