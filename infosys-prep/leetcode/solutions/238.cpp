// LC 238 Product of Array Except Self
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n = nums.size();
        vector<int> ans(n, 1);
        int left = 1;                       // product of nums[0..i-1]
        for (int i = 0; i < n; i++) { ans[i] = left; left *= nums[i]; }
        int right = 1;                      // product of nums[i+1..n-1]
        for (int i = n - 1; i >= 0; i--) { ans[i] *= right; right *= nums[i]; }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,4}; ok &= Solution().productExceptSelf(a) == vector<int>{24,12,8,6}; }
    { vector<int> a{-1,1,0,-3,3}; ok &= Solution().productExceptSelf(a) == vector<int>{0,0,9,0,0}; }
    mt19937 rng(7);
    for (int t = 0; t < 300 && ok; t++) {
        int n = 2 + rng() % 6; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 7) - 3;
        vector<int> e(n, 1); for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j) e[i] *= a[j];
        ok &= Solution().productExceptSelf(a) == e;
    }
    puts(ok ? "OK 238" : "FAIL 238");
}
