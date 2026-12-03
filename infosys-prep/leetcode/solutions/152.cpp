// LC 152 Maximum Product Subarray
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxProduct(vector<int>& nums) {
        // track both the max and min product of a subarray ending here: a negative flips them
        long long hi = nums[0], lo = nums[0], best = nums[0];
        for (int k = 1; k < (int)nums.size(); k++) {
            long long x = nums[k];
            if (x < 0) swap(hi, lo);
            hi = max(x, hi * x);     // extend or start fresh at x
            lo = min(x, lo * x);
            best = max(best, hi);
        }
        return (int)best;
    }
};
// ---- tests ----
int brute(const vector<int>& a) { long long b = LLONG_MIN; for (size_t i = 0; i < a.size(); i++) { long long p = 1; for (size_t j = i; j < a.size(); j++) { p *= a[j]; b = max(b, p); } } return (int)b; }
int main() {
    bool ok = true;
    { vector<int> a{2,3,-2,4}; ok &= Solution().maxProduct(a) == 6; }
    { vector<int> a{-2,0,-1}; ok &= Solution().maxProduct(a) == 0; }
    mt19937 rng(152);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 9; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 11) - 5;
        if (Solution().maxProduct(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 152" : "FAIL 152") << "\n";
}
