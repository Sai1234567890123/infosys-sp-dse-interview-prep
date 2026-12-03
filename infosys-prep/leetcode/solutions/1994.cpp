// LC 1994 The Number of Good Subsets
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfGoodSubsets(vector<int>& nums) {
        const long long MOD = 1'000'000'007;
        const int primes[10] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29};
        vector<long long> cnt(31, 0);
        for (int x : nums) cnt[x]++;
        vector<long long> dp(1 << 10, 0);             // dp[mask] = ways to pick numbers 2..30 using exactly primes in mask
        dp[0] = 1;
        for (int v = 2; v <= 30; v++) {
            if (!cnt[v]) continue;
            int pm = 0, x = v; bool squareFree = true;
            for (int i = 0; i < 10; i++)
                if (x % primes[i] == 0) {
                    x /= primes[i];
                    if (x % primes[i] == 0) squareFree = false;  // 4, 8, 9, 12, ... can never be used
                    pm |= 1 << i;
                }
            if (!squareFree) continue;
            for (int mask = (1 << 10) - 1; mask >= 0; mask--)   // descending: each value used at most once
                if ((mask & pm) == 0 && dp[mask])
                    dp[mask | pm] = (dp[mask | pm] + dp[mask] * cnt[v]) % MOD;  // choose which copy of v
        }
        long long total = 0;
        for (int mask = 1; mask < (1 << 10); mask++) total = (total + dp[mask]) % MOD;
        long long ones = 1;                           // every 1 can be added or not: times 2^(count of 1s)
        for (long long i = 0; i < cnt[1]; i++) ones = ones * 2 % MOD;
        return total * ones % MOD;
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int n = a.size(), c = 0;
    for (int s = 1; s < (1 << n); s++) {
        map<int, int> f; bool ok = true;
        for (int i = 0; i < n; i++) if (s >> i & 1) {
            int x = a[i];
            for (int p = 2; p <= x; p++) while (x % p == 0) { f[p]++; x /= p; }
        }
        if (f.empty()) ok = false;
        for (auto& [p, e] : f) if (e > 1) ok = false;
        c += ok;
    }
    return c;
}
int main() {
    bool good = true;
    auto check = [&](vector<int> v, int exp) {
        int got = Solution().numberOfGoodSubsets(v);
        if (got != exp) { good = false; printf("FAIL 1994 got %d exp %d\n", got, exp); }
    };
    check({1,2,3,4}, 6);
    check({4,2,3,15}, 5);
    mt19937 rng(48);
    for (int t = 0; t < 300 && good; t++) {
        int n = 1 + rng() % 12; vector<int> v(n);
        for (auto& x : v) x = 1 + rng() % 30;
        check(v, brute(v));
    }
    if (good) puts("OK 1994");
}
