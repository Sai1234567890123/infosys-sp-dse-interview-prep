// LC 1862 Sum of Floored Pairs
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int sumOfFlooredPairs(vector<int>& nums) {
        const long long MOD = 1e9 + 7;
        int mx = *max_element(nums.begin(), nums.end());
        vector<long long> cnt(mx + 1, 0);
        for (int x : nums) cnt[x]++;
        vector<long long> pre(mx + 1, 0);              // pre[v] = how many nums are <= v
        for (int v = 1; v <= mx; v++) pre[v] = pre[v - 1] + cnt[v];
        long long ans = 0;
        for (int d = 1; d <= mx; d++) {
            if (!cnt[d]) continue;
            // every x in [k*d, k*d + d - 1] has floor(x / d) = k
            for (long long lo = d, k = 1; lo <= mx; lo += d, k++) {
                long long hi = min<long long>(mx, lo + d - 1);
                long long inBlock = pre[hi] - pre[lo - 1];
                ans = (ans + k * inBlock % MOD * cnt[d]) % MOD;
            }
        }
        return (int)ans;   // harmonic sum: about mx * ln(mx) block steps in total
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    long long s = 0; for (int x : a) for (int y : a) s += x / y; return (int)(s % 1000000007);
}
int main() {
    bool ok = true;
    { vector<int> a{2,5,9}; ok &= Solution().sumOfFlooredPairs(a) == 10; }
    { vector<int> a{7,7,7,7,7,7,7}; ok &= Solution().sumOfFlooredPairs(a) == 49; }
    mt19937 rng(41);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 30, M = 1 + rng() % 100; vector<int> a(n); for (auto& x : a) x = 1 + rng() % M;
        if (Solution().sumOfFlooredPairs(a) != brute(a)) { ok = false; cout << "mismatch\n"; }
    }
    { vector<int> a(2000); for (auto& x : a) x = 1 + rng() % 100000; ok &= Solution().sumOfFlooredPairs(a) == brute(a); }
    cout << (ok ? "OK 1862" : "FAIL 1862") << "\n";
}
