// LC 1262 Greatest Sum Divisible by Three
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSumDivThree(vector<int>& nums) {
        // dp[r] = largest sum of a chosen subset with sum % 3 == r (INT_MIN = impossible)
        int dp[3] = {0, INT_MIN, INT_MIN};
        for (int x : nums) {
            int nd[3] = {dp[0], dp[1], dp[2]};   // skip x
            for (int r = 0; r < 3; r++)
                if (dp[r] != INT_MIN) {
                    int s = dp[r] + x;
                    nd[s % 3] = max(nd[s % 3], s);   // take x
                }
            copy(nd, nd + 3, dp);
        }
        return dp[0];
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int exp) { int r = Solution().maxSumDivThree(v); if (r != exp) { ok = false; printf("FAIL 1262 got %d exp %d\n", r, exp); } };
    chk({3,6,5,1,8}, 18); chk({4}, 0); chk({1,2,3,4,4}, 12);
    mt19937 rng(24);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 10 + 1; vector<int> v(n); for (auto& x : v) x = rng() % 20 + 1;
        int b = 0; for (int m = 0; m < (1 << n); m++) { int s = 0; for (int i = 0; i < n; i++) if (m >> i & 1) s += v[i]; if (s % 3 == 0) b = max(b, s); }
        chk(v, b);
    }
    if (ok) puts("OK 1262");
}
