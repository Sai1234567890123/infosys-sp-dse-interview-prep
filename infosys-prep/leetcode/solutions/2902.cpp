// LC 2902 Count of Sub-Multisets With Bounded Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countSubMultisets(vector<int>& nums, int l, int r) {
        const int MOD = 1e9 + 7;
        map<int, int> cnt;
        for (int x : nums) cnt[x]++;
        int zeros = cnt[0]; cnt.erase(0);
        // dp[s] = number of sub-multisets (of values handled so far) with sum s
        vector<long long> dp(r + 1, 0);
        dp[0] = 1;
        for (auto [v, c] : cnt) {   // at most ~200 distinct values since the total sum <= 2e4
            // bounded knapsack: new[s] = dp[s] + dp[s-v] + ... + dp[s-c*v]
            // computed as a sliding window sum along each residue class s mod v
            vector<long long> nd(r + 1, 0);
            for (int s = 0; s <= r; s++) {
                nd[s] = dp[s];
                if (s >= v) nd[s] += nd[s - v];                    // add the window shifted by one copy
                if (s >= (long long)(c + 1) * v) nd[s] -= dp[s - (c + 1) * v];  // drop the copy beyond c
                nd[s] = ((nd[s] % MOD) + MOD) % MOD;
            }
            dp = nd;
        }
        long long ans = 0;
        for (int s = l; s <= r; s++) ans = (ans + dp[s]) % MOD;
        return ans * (zeros + 1) % MOD;   // each zero count 0..zeros keeps the sum unchanged
    }
};
// ---- tests ----
long long brute(vector<int>& a, int l, int r) {
    int n = a.size(); set<vector<int>> seen;
    for (int mask = 0; mask < (1 << n); mask++) {
        vector<int> v; int s = 0;
        for (int i = 0; i < n; i++) if (mask >> i & 1) { v.push_back(a[i]); s += a[i]; }
        sort(v.begin(), v.end());
        if (s >= l && s <= r) seen.insert(v);
    }
    return seen.size();
}
int main() {
    bool ok = true;
    vector<int> a = {1,2,2,3}, b = {2,1,4,2,7}, c = {1,2,1,3,5,2};
    if (Solution().countSubMultisets(a, 6, 6) != 1) { ok = false; cout << "FAIL 2902 ex1\n"; }
    if (Solution().countSubMultisets(b, 1, 5) != 7) { ok = false; cout << "FAIL 2902 ex2\n"; }
    if (Solution().countSubMultisets(c, 3, 5) != 9) { ok = false; cout << "FAIL 2902 ex3\n"; }
    mt19937 rng(29);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> v(n); for (auto& x : v) x = rng() % 5;
        int l = rng() % 15, r = l + rng() % 15;
        if (brute(v, l, r) != Solution().countSubMultisets(v, l, r)) { ok = false; cout << "FAIL 2902 brute\n"; }
    }
    if (ok) cout << "OK 2902\n";
}
