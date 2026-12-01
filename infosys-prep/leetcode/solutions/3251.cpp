// LC 3251 Find the Count of Monotonic Pairs II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countOfPairs(vector<int>& nums) {
        const int MOD = 1e9 + 7;
        int n = nums.size(), M = *max_element(nums.begin(), nums.end());
        // dp[v] = ways so far with arr1[i] = v (arr2[i] = nums[i] - v)
        vector<long long> dp(M + 1, 0), pre(M + 1);
        for (int v = 0; v <= nums[0]; v++) dp[v] = 1;
        for (int i = 1; i < n; i++) {
            // need u <= v (arr1 up) and nums[i-1]-u >= nums[i]-v (arr2 down) -> u <= v - d
            int d = max(0, nums[i] - nums[i - 1]);
            pre[0] = dp[0];
            for (int v = 1; v <= M; v++) pre[v] = (pre[v - 1] + dp[v]) % MOD;
            vector<long long> nd(M + 1, 0);
            for (int v = d; v <= nums[i]; v++) nd[v] = pre[min(v - d, nums[i - 1])];
            dp = nd;
        }
        long long ans = 0;
        for (long long x : dp) ans = (ans + x) % MOD;
        return ans;
    }
};
// ---- tests ----
long long brute(vector<int>& a, int i, int last1, int last2) {
    if (i == (int)a.size()) return 1;
    long long r = 0;
    for (int v = last1; v <= a[i]; v++) if (a[i] - v <= last2) r += brute(a, i + 1, v, a[i] - v);
    return r;
}
int main() {
    bool ok = true;
    vector<int> a = {2,3,2}, b = {5,5,5,5};
    if (Solution().countOfPairs(a) != 4) { ok = false; cout << "FAIL 3251 ex1\n"; }
    if (Solution().countOfPairs(b) != 126) { ok = false; cout << "FAIL 3251 ex2\n"; }
    mt19937 rng(12);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 5 + 1; vector<int> v(n); for (auto& x : v) x = rng() % 8 + 1;
        if (brute(v, 0, 0, INT_MAX) != Solution().countOfPairs(v)) { ok = false; cout << "FAIL 3251 brute\n"; }
    }
    if (ok) cout << "OK 3251\n";
}
