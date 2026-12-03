// LC 45 Jump Game II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int jump(vector<int>& nums) {
        int n = nums.size(), jumps = 0, curEnd = 0, farthest = 0;
        for (int i = 0; i < n - 1; i++) {
            farthest = max(farthest, i + nums[i]);   // best reach from the current "level"
            if (i == curEnd) {                       // finished scanning this level: jump
                jumps++;
                curEnd = farthest;
            }
        }
        return jumps;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int exp) { int r = Solution().jump(v); if (r != exp) { ok = false; printf("FAIL 45 got %d exp %d\n", r, exp); } };
    chk({2,3,1,1,4}, 2); chk({2,3,0,1,4}, 2); chk({0}, 0);
    mt19937 rng(10);
    for (int t = 0; t < 300; t++) {   // brute: O(n^2) DP, keep only reachable cases
        int n = rng() % 8 + 1; vector<int> v(n); for (auto &x : v) x = rng() % 4;
        vector<int> dp(n, 1e9); dp[0] = 0;
        for (int i = 0; i < n; i++) if (dp[i] < 1e9) for (int j = i + 1; j <= min(n - 1, i + v[i]); j++) dp[j] = min(dp[j], dp[i] + 1);
        if (dp[n - 1] < 1e9) chk(v, dp[n - 1]);
    }
    if (ok) puts("OK 45");
}
