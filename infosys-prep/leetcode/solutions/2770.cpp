// LC 2770 Maximum Number of Jumps to Reach the Last Index
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumJumps(vector<int>& nums, int target) {
        int n = nums.size();
        vector<int> dp(n, -1);                          // dp[j] = max jumps to reach j, -1 = unreachable
        dp[0] = 0;
        for (int j = 1; j < n; j++)
            for (int i = 0; i < j; i++)
                if (dp[i] >= 0 && llabs((long long)nums[j] - nums[i]) <= target)  // allowed jump i -> j
                    dp[j] = max(dp[j], dp[i] + 1);
        return dp[n - 1];
    }
};
// ---- tests ----
int brute(vector<int> &a, int t, int i) {   // explore every jump path from i
    int n = a.size(); if (i == n - 1) return 0; int best = -1;
    for (int j = i + 1; j < n; j++) if (llabs((long long)a[j] - a[i]) <= t) { int r = brute(a, t, j); if (r >= 0) best = max(best, r + 1); }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,3,6,4,1,2}; ok &= Solution().maximumJumps(a, 2) == 3; }
    { vector<int> a{1,3,6,4,1,2}; ok &= Solution().maximumJumps(a, 3) == 5; }
    { vector<int> a{1,3,6,4,1,2}; ok &= Solution().maximumJumps(a, 0) == -1; }
    mt19937 rng(2770);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 8, t = rng() % 5; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 11) - 5;
        if (Solution().maximumJumps(a, t) != brute(a, t, 0)) ok = false;
    }
    cout << (ok ? "OK 2770" : "FAIL 2770") << endl;
}
