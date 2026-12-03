// LC 1425 Constrained Subsequence Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int constrainedSubsetSum(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> dp(n);              // dp[i] = best sum of a valid subsequence ending at i
        deque<int> dq;                  // indices in window [i-k, i-1], dp values decreasing
        int best = INT_MIN;
        for (int i = 0; i < n; i++) {
            if (!dq.empty() && dq.front() < i - k) dq.pop_front();       // out of range
            dp[i] = nums[i] + max(0, dq.empty() ? 0 : dp[dq.front()]);   // extend best previous, or start fresh
            while (!dq.empty() && dp[dq.back()] <= dp[i]) dq.pop_back(); // dominated entries never needed
            dq.push_back(i);
            best = max(best, dp[i]);
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& a, int k) {
    int n = a.size(), best = INT_MIN;
    for (int m = 1; m < (1 << n); m++) {
        int s = 0, last = -1; bool ok = true;
        for (int i = 0; i < n; i++) if (m >> i & 1) { if (last >= 0 && i - last > k) ok = false; last = i; s += a[i]; }
        if (ok) best = max(best, s);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{10,2,-10,5,20}; ok &= Solution().constrainedSubsetSum(a, 2) == 37; }
    { vector<int> a{-1,-2,-3}; ok &= Solution().constrainedSubsetSum(a, 1) == -1; }
    { vector<int> a{10,-2,-10,-5,20}; ok &= Solution().constrainedSubsetSum(a, 2) == 23; }
    if (!ok) cout << "FAIL 1425 examples\n";
    mt19937 rng(1425);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12, k = 1 + rng() % n; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 21) - 10;
        if (Solution().constrainedSubsetSum(a, k) != brute(a, k)) { ok = false; cout << "FAIL 1425 brute\n"; }
    }
    cout << (ok ? "OK 1425" : "FAIL 1425") << "\n";
}
