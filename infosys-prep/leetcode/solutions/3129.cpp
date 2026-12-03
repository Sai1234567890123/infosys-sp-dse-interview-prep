// LC 3129 Find All Possible Stable Binary Arrays I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfStableArrays(int zero, int one, int limit) {
        const long long MOD = 1e9 + 7;
        // dp[i][j][b] = stable arrays with i zeros and j ones that end with bit b
        vector<vector<array<long long, 2>>> dp(zero + 1, vector<array<long long, 2>>(one + 1, {0, 0}));
        for (int i = 1; i <= min(zero, limit); i++) dp[i][0][0] = 1;   // only zeros, short enough
        for (int j = 1; j <= min(one, limit); j++) dp[0][j][1] = 1;    // only ones
        for (int i = 1; i <= zero; i++)
            for (int j = 1; j <= one; j++) {
                // append a 0 to any stable array with (i-1, j) ...
                long long v0 = dp[i - 1][j][0] + dp[i - 1][j][1];
                // ... except those whose last limit+1 elements are now all 0:
                // they are a stable array (i-limit-1, j) ending in 1, followed by limit+1 zeros
                if (i - limit - 1 >= 0) v0 -= dp[i - limit - 1][j][1];
                long long v1 = dp[i][j - 1][0] + dp[i][j - 1][1];
                if (j - limit - 1 >= 0) v1 -= dp[i][j - limit - 1][0];
                dp[i][j][0] = ((v0 % MOD) + MOD) % MOD;
                dp[i][j][1] = ((v1 % MOD) + MOD) % MOD;
            }
        return (dp[zero][one][0] + dp[zero][one][1]) % MOD;
    }
};
// ---- tests ----
int brute(int z, int o, int lim) {
    int n = z + o, cnt = 0;
    for (int m = 0; m < (1 << n); m++) {
        if (__builtin_popcount(m) != o) continue;
        int run = 0, prev = -1; bool good = true;
        for (int i = 0; i < n; i++) { int b = m >> i & 1; run = (b == prev) ? run + 1 : 1; prev = b; if (run > lim) good = false; }
        cnt += good;
    }
    return cnt;
}
int main() {
    bool ok = true;
    auto chk = [&](int z, int o, int l, int want, const char* tag) {
        int r = Solution().numberOfStableArrays(z, o, l);
        if (r != want) { ok = false; cout << "FAIL 3129 " << tag << " " << z << " " << o << " " << l << " got " << r << " want " << want << "\n"; }
    };
    chk(1, 1, 2, 2, "ex1");
    chk(1, 2, 1, 1, "ex2");
    chk(3, 3, 2, 14, "ex3");
    for (int z = 1; z <= 8; z++) for (int o = 1; o <= 8; o++) for (int l = 1; l <= 5; l++) chk(z, o, l, brute(z, o, l), "brute");
    Solution().numberOfStableArrays(200, 200, 200);
    cout << (ok ? "OK 3129" : "FAIL 3129") << "\n";
}
