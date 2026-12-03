// LC 53 Maximum Subarray
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int cur = nums[0], best = nums[0];   // cur = best sum of a subarray ending here
        for (size_t i = 1; i < nums.size(); i++) {
            cur = max(nums[i], cur + nums[i]);   // extend, or start fresh if the prefix hurts
            best = max(best, cur);
        }
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int exp) { int r = Solution().maxSubArray(v); if (r != exp) { ok = false; printf("FAIL 53 got %d exp %d\n", r, exp); } };
    chk({-2,1,-3,4,-1,2,1,-5,4}, 6); chk({1}, 1); chk({5,4,-1,7,8}, 23);
    mt19937 rng(3);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 10 + 1; vector<int> v(n); for (auto& x : v) x = (int)(rng() % 21) - 10;
        int b = INT_MIN; for (int i = 0; i < n; i++) { int s = 0; for (int j = i; j < n; j++) { s += v[j]; b = max(b, s); } }
        chk(v, b);
    }
    if (ok) puts("OK 53");
}
