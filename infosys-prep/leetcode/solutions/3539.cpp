// LC 3539 Find Sum of Array Product of Magical Sequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const long long MOD = 1e9 + 7;
    long long power(long long b, long long e) { long long r = 1; b %= MOD; for (; e; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD; return r; }
public:
    int magicalSum(int m, int k, vector<int>& nums) {
        int n = nums.size();
        // a sequence is magical when popcount(sum of 2^seq[i]) == k; only how many times
        // each index is used (c_i) matters, and each multiset appears m! / prod(c_i!) times
        vector<long long> fact(m + 1, 1), inv(m + 1, 1);
        for (int i = 1; i <= m; i++) fact[i] = fact[i - 1] * i % MOD;
        for (int i = 0; i <= m; i++) inv[i] = power(fact[i], MOD - 2);
        // dp[j][carry][bits]: j indices used so far, carry into the current bit, set bits fixed so far
        // value = sum of prod(nums[i]^c_i / c_i!)
        auto idx = [&](int j, int c, int b) { return (j * (m + 1) + c) * (k + 1) + b; };
        vector<long long> dp((m + 1) * (m + 1) * (k + 1), 0);
        dp[idx(0, 0, 0)] = 1;
        for (int i = 0; i < n; i++) {
            vector<long long> pw(m + 1, 1);                   // nums[i]^c / c!
            for (int c = 1; c <= m; c++) pw[c] = pw[c - 1] * (nums[i] % MOD) % MOD;
            for (int c = 0; c <= m; c++) pw[c] = pw[c] * inv[c] % MOD;
            vector<long long> nd(dp.size(), 0);
            for (int j = 0; j <= m; j++)
                for (int cr = 0; cr <= m; cr++)
                    for (int b = 0; b <= k; b++) {
                        long long v = dp[idx(j, cr, b)];
                        if (!v) continue;
                        for (int c = 0; j + c <= m; c++) {    // use index i exactly c times
                            int tot = cr + c;
                            int nb = b + (tot & 1);           // bit i of the final sum
                            if (nb > k) continue;
                            int ncr = tot >> 1;
                            long long& t = nd[idx(j + c, ncr, nb)];
                            t = (t + v * pw[c]) % MOD;
                        }
                    }
            dp.swap(nd);
        }
        long long ans = 0;
        for (int cr = 0; cr <= m; cr++)
            for (int b = 0; b <= k; b++)
                if (b + __builtin_popcount(cr) == k)          // leftover carry adds its own bits
                    ans = (ans + dp[idx(m, cr, b)]) % MOD;
        return ans * fact[m] % MOD;
    }
};
// ---- tests ----
int brute(int m, int k, vector<int>& nums) {   // every sequence of length m
    int n = nums.size(); long long ans = 0; vector<int> seq(m, 0);
    while (true) {
        long long s = 0, p = 1; for (int x : seq) { s += 1LL << x; p = p * nums[x] % 1000000007; }
        if (__builtin_popcountll(s) == k) ans = (ans + p) % 1000000007;
        int q = 0; while (q < m && ++seq[q] == n) seq[q++] = 0;
        if (q == m) break;
    }
    return ans;
}
int main() {
    bool ok = true;
    { vector<int> a = {1,10,100,10000,1000000}; if (Solution().magicalSum(5, 5, a) != 991600007) { ok = false; cout << "FAIL 3539 ex1\n"; } }
    { vector<int> a = {5,4,3,2,1}; if (Solution().magicalSum(2, 2, a) != 170) { ok = false; cout << "FAIL 3539 ex2\n"; } }
    { vector<int> a = {28}; if (Solution().magicalSum(1, 1, a) != 28) { ok = false; cout << "FAIL 3539 ex3\n"; } }
    mt19937 rng(3539);
    for (int it = 0; it < 300 && ok; it++) {
        int n = rng() % 4 + 1, m = rng() % 5 + 1, k = rng() % m + 1; vector<int> a(n); for (auto& x : a) x = rng() % 100000000 + 1;
        if (Solution().magicalSum(m, k, a) != brute(m, k, a)) { ok = false; cout << "FAIL 3539 brute\n"; }
    }
    vector<int> big(50); for (auto& x : big) x = rng() % 100000000 + 1;
    auto t0 = clock(); Solution().magicalSum(30, 15, big); if (clock() - t0 > 2 * CLOCKS_PER_SEC) { ok = false; cout << "FAIL 3539 slow\n"; }
    if (ok) cout << "OK 3539\n";
}
