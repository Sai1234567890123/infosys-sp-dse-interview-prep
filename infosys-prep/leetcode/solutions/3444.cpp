// LC 3444 Minimum Increments for Target Multiples in an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumIncrements(vector<int>& nums, vector<int>& target) {
        int m = target.size(), full = (1 << m) - 1;
        // lcm of every subset of targets: one number serving that subset must be a multiple of it
        vector<long long> L(1 << m, 1);
        for (int mask = 1; mask <= full; mask++) {
            int i = __builtin_ctz(mask);
            long long a = L[mask & (mask - 1)], b = target[i];
            L[mask] = a / __gcd(a, b) * b;    // at most 1e16, fits in long long
        }
        const long long INF = LLONG_MAX / 4;
        // dp[mask] = min cost so that the targets in mask are covered by the numbers seen so far
        vector<long long> dp(1 << m, INF);
        dp[0] = 0;
        for (int x : nums) {
            vector<long long> nd = dp;
            for (int sub = 1; sub <= full; sub++) {
                long long cost = (L[sub] - x % L[sub]) % L[sub];   // raise x to the next multiple
                for (int mask = 0; mask <= full; mask++)
                    if (dp[mask] < INF) nd[mask | sub] = min(nd[mask | sub], dp[mask] + cost);
            }
            dp = nd;
        }
        return (int)dp[full];
    }
};
// ---- tests ----
// brute: give each target an owner index, each owner raised to the next multiple of the lcm of its targets
long long brute(vector<int>& nums, vector<int>& t) {
    int n = nums.size(), m = t.size(); long long best = LLONG_MAX;
    vector<int> own(m, 0);
    while (true) {
        map<int, long long> l;
        for (int i = 0; i < m; i++) { long long a = l.count(own[i]) ? l[own[i]] : 1; l[own[i]] = a / __gcd(a, (long long)t[i]) * t[i]; }
        long long c = 0; for (auto [i, v] : l) c += (v - nums[i] % v) % v;
        best = min(best, c);
        int p = 0; while (p < m && ++own[p] == n) own[p++] = 0;
        if (p == m) break;
    }
    return best;
}
int main() {
    bool ok = true;
    vector<int> a = {1,2,3}, ta = {4}, b = {8,4}, tb = {10,5}, c = {7,9,10}, tc = {7};
    if (Solution().minimumIncrements(a, ta) != 1) { ok = false; cout << "FAIL 3444 ex1\n"; }
    if (Solution().minimumIncrements(b, tb) != 2) { ok = false; cout << "FAIL 3444 ex2\n"; }
    if (Solution().minimumIncrements(c, tc) != 0) { ok = false; cout << "FAIL 3444 ex3\n"; }
    mt19937 rng(28);
    for (int t = 0; t < 500 && ok; t++) {
        int m = rng() % 4 + 1, n = m + rng() % 4; vector<int> nums(n), tg(m);
        for (auto& x : nums) x = rng() % 30 + 1;
        for (auto& x : tg) x = rng() % 12 + 1;
        if (brute(nums, tg) != Solution().minimumIncrements(nums, tg)) { ok = false; cout << "FAIL 3444 brute\n"; }
    }
    if (ok) cout << "OK 3444\n";
}
