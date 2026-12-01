// LC 3578 Count Partitions With Max-Min Difference at Most K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countPartitions(vector<int>& nums, int k) {
        const int MOD = 1e9 + 7;
        int n = nums.size();
        // dp[i] = ways to partition the first i elements; pre[i] = dp[0] + ... + dp[i]
        vector<long long> dp(n + 1, 0), pre(n + 1, 0);
        dp[0] = pre[0] = 1;
        deque<int> mx, mn;  // monotonic deques for the window [l, i]
        int l = 0;
        for (int i = 0; i < n; i++) {
            while (!mx.empty() && nums[mx.back()] <= nums[i]) mx.pop_back();
            while (!mn.empty() && nums[mn.back()] >= nums[i]) mn.pop_back();
            mx.push_back(i); mn.push_back(i);
            while (nums[mx.front()] - nums[mn.front()] > k) {   // shrink until the window is valid
                l++;
                if (mx.front() < l) mx.pop_front();
                if (mn.front() < l) mn.pop_front();
            }
            // last segment is [j, i] for any j in [l, i] -> dp[i+1] = dp[l] + ... + dp[i]
            dp[i + 1] = (pre[i] - (l ? pre[l - 1] : 0) + MOD) % MOD;
            pre[i + 1] = (pre[i] + dp[i + 1]) % MOD;
        }
        return dp[n];
    }
};
// ---- tests ----
long long brute(vector<int>& a, int k) {
    int n = a.size(); vector<long long> dp(n + 1, 0); dp[0] = 1;
    for (int i = 1; i <= n; i++) for (int j = 0; j < i; j++) {
        int mx = *max_element(a.begin() + j, a.begin() + i), mn = *min_element(a.begin() + j, a.begin() + i);
        if (mx - mn <= k) dp[i] += dp[j];
    }
    return dp[n] % 1000000007;
}
int main() {
    bool ok = true;
    vector<int> a = {9,4,1,3,7}, b = {3,3,4};
    if (Solution().countPartitions(a, 4) != 6) { ok = false; cout << "FAIL 3578 ex1\n"; }
    if (Solution().countPartitions(b, 0) != 2) { ok = false; cout << "FAIL 3578 ex2\n"; }
    mt19937 rng(15);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 12 + 2; vector<int> v(n); for (auto& x : v) x = rng() % 10 + 1; int k = rng() % 6;
        if (brute(v, k) != Solution().countPartitions(v, k)) { ok = false; cout << "FAIL 3578 brute\n"; }
    }
    if (ok) cout << "OK 3578\n";
}
