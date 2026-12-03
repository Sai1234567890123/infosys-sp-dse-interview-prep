// LC 2915 Length of the Longest Subsequence That Sums to Target
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int lengthOfLongestSubsequence(vector<int>& nums, int target) {
        vector<int> dp(target + 1, -1);   // dp[s] = max items summing exactly to s, -1 = impossible
        dp[0] = 0;
        for (int x : nums)
            for (int s = target; s >= x; s--)   // go downwards so each item is used at most once
                if (dp[s - x] >= 0) dp[s] = max(dp[s], dp[s - x] + 1);
        return dp[target];
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int t, int exp) { int r = Solution().lengthOfLongestSubsequence(v, t); if (r != exp) { ok = false; printf("FAIL 2915 got %d exp %d\n", r, exp); } };
    chk({1,2,3,4,5}, 9, 3); chk({4,1,3,2,1,5}, 7, 4); chk({1,1,5,4,5}, 3, -1);
    mt19937 rng(13);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 10 + 1; vector<int> v(n); for (auto& x : v) x = rng() % 8 + 1; int tg = rng() % 25 + 1;
        int b = -1; for (int m = 1; m < (1 << n); m++) { int s = 0; for (int i = 0; i < n; i++) if (m >> i & 1) s += v[i]; if (s == tg) b = max(b, __builtin_popcount(m)); }
        chk(v, tg, b);
    }
    if (ok) puts("OK 2915");
}
