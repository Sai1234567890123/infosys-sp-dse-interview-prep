// LC 3428 Maximum and Minimum Sums of at Most Size K Subsequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const long long MOD = 1e9 + 7;
    long long pw(long long b, long long e) { long long r = 1; b %= MOD; for (; e; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD; return r; }
public:
    int minMaxSums(vector<int>& nums, int k) {
        int n = nums.size();
        sort(nums.begin(), nums.end());
        vector<long long> f(n + 1, 1), inv(n + 1, 1);
        for (int i = 1; i <= n; i++) f[i] = f[i - 1] * i % MOD;
        inv[n] = pw(f[n], MOD - 2);
        for (int i = n; i > 0; i--) inv[i - 1] = inv[i] * i % MOD;
        auto C = [&](int a, int b) { return (b < 0 || b > a) ? 0LL : f[a] * inv[b] % MOD * inv[a - b] % MOD; };
        long long ans = 0;
        for (int i = 0; i < n; i++) {
            // nums[i] is the max when the other picks come from the i smaller elements,
            // and the min when they come from the n-1-i larger elements (ties broken by index)
            long long ways = 0;
            for (int j = 0; j < k; j++) ways += C(i, j) + C(n - 1 - i, j);
            ans = (ans + ways % MOD * (nums[i] % MOD)) % MOD;
        }
        return (int)ans;
    }
};
// ---- tests ----
long long brute(vector<int> v, int k) {
    int n = v.size(); long long s = 0;
    for (int m = 1; m < (1 << n); m++) { if (__builtin_popcount(m) > k) continue; long long mn = LLONG_MAX, mx = LLONG_MIN;
        for (int i = 0; i < n; i++) if (m >> i & 1) { mn = min(mn, (long long)v[i]); mx = max(mx, (long long)v[i]); }
        s += mn + mx; }
    return s % 1000000007;
}
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,2,3}, b = {5,0,6}, c = {1,1,1};
    ok &= sol.minMaxSums(a, 2) == 24;
    ok &= sol.minMaxSums(b, 1) == 22;
    ok &= sol.minMaxSums(c, 2) == 12;
    mt19937 rng(3428);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 10 + 1, k = rng() % n + 1; vector<int> v(n); for (int& x : v) x = rng() % 10;
        if (sol.minMaxSums(v, k) != brute(v, k)) ok = false;
    }
    puts(ok ? "OK 3428" : "FAIL 3428");
}
