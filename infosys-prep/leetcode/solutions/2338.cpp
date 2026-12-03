// LC 2338 Count the Number of Ideal Arrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int idealArrays(int n, int maxValue) {
        const long long MOD = 1e9 + 7;
        // an ideal array ending at v: each prime power p^e of v is spread over n-1 "step" slots,
        // which is choosing e items with repetition from n slots: C(n - 1 + e, e)
        int E = 14;  // 2^14 > 1e4, so exponents are at most 13
        vector<vector<long long>> C(n + E, vector<long long>(E + 1, 0));
        for (int i = 0; i < n + E; i++) {
            C[i][0] = 1;
            for (int j = 1; j <= min(i, E); j++) C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % MOD;
        }
        long long ans = 0;
        for (int v = 1; v <= maxValue; v++) {
            long long ways = 1; int x = v;
            for (int p = 2; p * p <= x; p++) {
                int e = 0;
                while (x % p == 0) { x /= p; e++; }
                if (e) ways = ways * C[n - 1 + e][e] % MOD;
            }
            if (x > 1) ways = ways * C[n][1] % MOD;   // leftover prime with exponent 1
            ans = (ans + ways) % MOD;
        }
        return ans;
    }
};
// ---- tests ----
long long brute(int n, int mx) {
    vector<long long> dp(mx + 1, 1); dp[0] = 0;   // arrays of length 1 ending at v
    for (int len = 2; len <= n; len++) {
        vector<long long> nd(mx + 1, 0);
        for (int v = 1; v <= mx; v++) for (int w = v; w <= mx; w += v) nd[w] = (nd[w] + dp[v]) % 1000000007;
        dp = nd;
    }
    long long s = 0; for (auto x : dp) s = (s + x) % 1000000007; return s;
}
int main() {
    bool ok = true;
    if (Solution().idealArrays(2, 5) != 10) { ok = false; cout << "FAIL 2338 ex1\n"; }
    if (Solution().idealArrays(5, 3) != 11) { ok = false; cout << "FAIL 2338 ex2\n"; }
    mt19937 rng(21);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 30 + 2, mx = rng() % 200 + 1;
        if (brute(n, mx) != Solution().idealArrays(n, mx)) { ok = false; cout << "FAIL 2338 brute\n"; }
    }
    Solution().idealArrays(10000, 10000);
    if (ok) cout << "OK 2338\n";
}
