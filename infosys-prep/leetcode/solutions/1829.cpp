// LC 1829 Maximum XOR for Each Query
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> getMaximumXor(vector<int>& nums, int maximumBit) {
        int mask = (1 << maximumBit) - 1, x = 0;
        for (int v : nums) x ^= v;                 // XOR of the whole array
        vector<int> res;
        for (int i = nums.size() - 1; i >= 0; i--) {
            res.push_back(~x & mask);              // k flips every 0 bit of x to reach mask
            x ^= nums[i];                          // remove the last element
        }
        return res;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {0,1,1,3}, b = {2,3,4,7}, c = {0,1,2,2,5,7};
    ok &= sol.getMaximumXor(a, 2) == vector<int>({0,3,2,3});
    ok &= sol.getMaximumXor(b, 3) == vector<int>({5,2,6,5});
    ok &= sol.getMaximumXor(c, 3) == vector<int>({4,3,6,4,6,7});
    mt19937 rng(12);
    for (int t = 0; t < 300 && ok; t++) {
        int mb = rng() % 5 + 1, n = rng() % 8 + 1; vector<int> v(n);
        for (int& x : v) x = rng() % (1 << mb);
        sort(v.begin(), v.end());
        vector<int> got = sol.getMaximumXor(v, mb), exp;
        for (int len = n; len >= 1; len--) {
            int x = 0; for (int i = 0; i < len; i++) x ^= v[i];
            int bk = 0, bv = -1;
            for (int k = 0; k < (1 << mb); k++) if ((x ^ k) > bv) { bv = x ^ k; bk = k; }
            exp.push_back(bk);
        }
        if (got != exp) ok = false;
    }
    puts(ok ? "OK 1829" : "FAIL 1829");
}
