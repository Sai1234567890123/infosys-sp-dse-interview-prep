// LC 2572 Count the Number of Square-Free Subsets
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int squareFreeSubsets(vector<int>& nums) {
        const long long MOD = 1e9 + 7;
        int primes[10] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29};
        // mask[v] = set of primes dividing v, or -1 if v itself has a squared factor
        vector<int> mask(31, 0);
        for (int v = 2; v <= 30; v++)
            for (int i = 0; i < 10; i++)
                if (v % primes[i] == 0) {
                    if (v % (primes[i] * primes[i]) == 0) { mask[v] = -1; break; }
                    mask[v] |= 1 << i;
                }
        // dp[m] = subsets (ignoring 1s) whose product's prime set is exactly m; primes must not repeat
        vector<long long> dp(1 << 10, 0);
        dp[0] = 1;
        long long ones = 0;
        for (int x : nums) {
            if (x == 1) { ones++; continue; }
            int mk = mask[x];
            if (mk < 0) continue;
            for (int m = (1 << 10) - 1; m >= 0; m--)          // backwards: each element used at most once
                if ((m & mk) == 0 && dp[m]) dp[m | mk] = (dp[m | mk] + dp[m]) % MOD;
        }
        long long total = 0;
        for (auto v : dp) total = (total + v) % MOD;
        long long p2 = 1;
        for (int i = 0; i < ones; i++) p2 = p2 * 2 % MOD;   // each 1 can be in or out freely
        return (int)((total * p2 % MOD - 1 + MOD) % MOD);   // remove the empty subset
    }
};
// ---- tests ----
long long brute(vector<int>& a) {
    int n = a.size(); long long c = 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        long long p = 1; for (int i = 0; i < n; i++) if (mask >> i & 1) p *= a[i];
        bool g = true; for (long long d = 2; d * d <= p; d++) if (p % (d * d) == 0) { g = false; break; }
        c += g;
    }
    return c;
}
int main() {
    bool ok = true;
    vector<int> a = {3,4,4,5}, b = {1};
    if (Solution().squareFreeSubsets(a) != 3) { ok = false; cout << "FAIL 2572 ex1\n"; }
    if (Solution().squareFreeSubsets(b) != 1) { ok = false; cout << "FAIL 2572 ex2\n"; }
    mt19937 rng(34);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> v(n); for (auto& x : v) x = rng() % 30 + 1;
        if (brute(v) != Solution().squareFreeSubsets(v)) { ok = false; cout << "FAIL 2572 brute\n"; }
    }
    if (ok) cout << "OK 2572\n";
}
