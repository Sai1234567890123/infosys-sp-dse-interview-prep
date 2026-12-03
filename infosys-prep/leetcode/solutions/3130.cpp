// LC 3130 Find All Possible Stable Binary Arrays II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfStableArrays(int zero, int one, int limit) {
        const long long MOD = 1e9 + 7;
        // dp[i][j][b] = arrays with i zeros, j ones, no run longer than limit, ending with bit b
        vector<vector<array<long long, 2>>> dp(zero + 1, vector<array<long long, 2>>(one + 1, {0, 0}));
        for (int i = 1; i <= min(zero, limit); i++) dp[i][0][0] = 1;   // all zeros
        for (int j = 1; j <= min(one, limit); j++) dp[0][j][1] = 1;    // all ones
        for (int i = 1; i <= zero; i++)
            for (int j = 1; j <= one; j++) {
                // append a 0 to anything with i-1 zeros, then remove arrays whose last zero-run
                // would become limit+1 long: those are (i-limit-1 zeros, j ones, ending in 1) + limit+1 zeros
                long long a = dp[i - 1][j][0] + dp[i - 1][j][1];
                if (i > limit) a -= dp[i - limit - 1][j][1];
                long long b = dp[i][j - 1][0] + dp[i][j - 1][1];
                if (j > limit) b -= dp[i][j - limit - 1][0];
                dp[i][j][0] = ((a % MOD) + MOD) % MOD;
                dp[i][j][1] = ((b % MOD) + MOD) % MOD;
            }
        return (int)((dp[zero][one][0] + dp[zero][one][1]) % MOD);
    }
};
// ---- tests ----
int brute(int z, int o, int lim) {
    int n = z + o, c = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (__builtin_popcount(mask) != o) continue;
        int run = 0, okk = 1;
        for (int i = 0; i < n; i++) {
            if (i > 0 && ((mask >> i) & 1) == ((mask >> (i - 1)) & 1)) run++; else run = 1;
            if (run > lim) okk = 0;
        }
        c += okk;
    }
    return c;
}
int main() {
    bool ok = true;
    vector<tuple<int,int,int,int>> tests = {{1,1,2,2}, {1,2,1,1}, {3,3,2,14}};
    for (auto& [z, o, l, exp] : tests) {
        int got = Solution().numberOfStableArrays(z, o, l);
        if (got != exp) { ok = false; cout << "FAIL 3130 got " << got << " exp " << exp << "\n"; }
    }
    for (int z = 1; z <= 7 && ok; z++) for (int o = 1; o <= 7 && ok; o++) for (int l = 1; l <= 8 && ok; l++) {
        int g = Solution().numberOfStableArrays(z, o, l), b = brute(z, o, l);
        if (g != b) { ok = false; cout << "FAIL 3130 brute z=" << z << " o=" << o << " l=" << l << " got " << g << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 3130\n";
}
