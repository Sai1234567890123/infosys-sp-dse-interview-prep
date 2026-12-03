// LC 213 House Robber II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // linear house robber on nums[l..r]
    int robLine(const vector<int>& nums, int l, int r) {
        int prev2 = 0, prev1 = 0;
        for (int i = l; i <= r; i++) {
            int cur = max(prev1, prev2 + nums[i]);
            prev2 = prev1;
            prev1 = cur;
        }
        return prev1;
    }
public:
    int rob(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) return nums[0];
        // first and last are neighbours: either skip the first house or skip the last house
        return max(robLine(nums, 0, n - 2), robLine(nums, 1, n - 1));
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    int n = a.size(), b = 0;
    for (int m = 0; m < (1 << n); m++) {
        if (m & (m >> 1)) continue;
        if (n > 1 && (m & 1) && (m >> (n - 1) & 1)) continue;
        int s = 0; for (int i = 0; i < n; i++) if (m >> i & 1) s += a[i]; b = max(b, s);
    }
    return b;
}
int main() {
    bool ok = true;
    { vector<int> a{2,3,2}; ok &= Solution().rob(a) == 3; }
    { vector<int> a{1,2,3,1}; ok &= Solution().rob(a) == 4; }
    { vector<int> a{1,2,3}; ok &= Solution().rob(a) == 3; }
    mt19937 rng(213);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto &x : a) x = rng() % 20;
        if (Solution().rob(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 213" : "FAIL 213") << "\n";
}
