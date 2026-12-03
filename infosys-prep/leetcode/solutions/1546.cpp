// LC 1546 Maximum Number of Non-Overlapping Subarrays With Sum Equals Target
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxNonOverlapping(vector<int>& nums, int target) {
        unordered_set<long long> seen{0};   // prefix sums since the last cut (0 = empty prefix)
        long long pre = 0;
        int cnt = 0;
        for (int x : nums) {
            pre += x;
            if (seen.count(pre - target)) {  // a subarray ending here sums to target
                cnt++;                       // take it greedily: it ends as early as possible
                seen.clear();                // start fresh after the cut
                pre = 0;
                seen.insert(0);
            } else {
                seen.insert(pre);
            }
        }
        return cnt;
    }
};
// ---- tests ----
int brute(vector<int> a, int t) {
    int n = a.size(); vector<int> dp(n + 1, 0);   // dp[i] = best using first i elements
    for (int i = 1; i <= n; i++) {
        dp[i] = dp[i - 1]; long long s = 0;
        for (int j = i - 1; j >= 0; j--) { s += a[j]; if (s == t) dp[i] = max(dp[i], dp[j] + 1); }
    }
    return dp[n];
}
int main() {
    bool ok = true;
    { vector<int> a{1,1,1,1,1}; ok &= Solution().maxNonOverlapping(a, 2) == 2; }
    { vector<int> a{-1,3,5,1,4,2,-9}; ok &= Solution().maxNonOverlapping(a, 6) == 2; }
    if (!ok) { cout << "FAIL 1546 examples\n"; return 0; }
    mt19937 rng(7);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 9) - 4;
        int t = rng() % 6;
        if (Solution().maxNonOverlapping(a, t) != brute(a, t)) { ok = false; break; }
    }
    cout << (ok ? "OK 1546" : "FAIL 1546 brute") << "\n";
}
