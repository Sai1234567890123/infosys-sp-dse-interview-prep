// LC 1696 Jump Game VI
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxResult(vector<int>& nums, int k) {
        int n = nums.size();
        vector<long long> dp(n);          // dp[i] = best score ending exactly at i
        deque<int> dq;                    // indices in window [i-k, i-1], dp values decreasing
        dp[0] = nums[0]; dq.push_back(0);
        for (int i = 1; i < n; i++) {
            if (dq.front() < i - k) dq.pop_front();          // left the window
            dp[i] = dp[dq.front()] + nums[i];                // front holds the window maximum
            while (!dq.empty() && dp[dq.back()] <= dp[i]) dq.pop_back(); // dominated entries
            dq.push_back(i);
        }
        return (int)dp[n - 1];
    }
};
// ---- tests ----
int brute(vector<int>& a, int k) { int n = a.size(); vector<long long> dp(n, LLONG_MIN); dp[0] = a[0];
    for (int i = 1; i < n; i++) for (int j = max(0, i - k); j < i; j++) dp[i] = max(dp[i], dp[j] + a[i]);
    return dp[n - 1]; }
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,-1,-2,4,-7,3},{10,-5,-2,4,0,3},{1,-5,-20,4,-1,3,-6,-3}}; vector<int> ks = {2,3,2}, out = {7,17,0};
    for (int i = 0; i < 3; i++) if (Solution().maxResult(in[i], ks[i]) != out[i]) { ok = false; cout << "FAIL 1696 ex" << i + 1 << "\n"; }
    mt19937 rng(16);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 12 + 1, k = rng() % 5 + 1; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 21) - 10;
        if (Solution().maxResult(a, k) != brute(a, k)) { ok = false; cout << "FAIL 1696 brute\n"; }
    }
    if (ok) cout << "OK 1696\n";
}
