// LC 713 Subarray Product Less Than K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numSubarrayProductLessThanK(vector<int>& nums, int k) {
        if (k <= 1) return 0;            // all elements are >= 1, so no product is < 1
        long long prod = 1;
        int count = 0, l = 0;
        for (int r = 0; r < (int)nums.size(); r++) {
            prod *= nums[r];
            while (prod >= k) prod /= nums[l++];   // shrink until the product is small again
            count += r - l + 1;                    // every subarray ending at r and starting in [l, r]
        }
        return count;
    }
};
// ---- tests ----
int brute(vector<int>& a, int k) {
    int c = 0;
    for (size_t i = 0; i < a.size(); i++) { long long p = 1; for (size_t j = i; j < a.size(); j++) { p *= a[j]; if (p >= k) break; c++; } }
    return c;
}
int main() {
    bool ok = true;
    vector<tuple<vector<int>,int,int>> ex = {{{10,5,2,6},100,8},{{1,2,3},0,0}};
    for (auto& [v, k, e] : ex) if (Solution().numSubarrayProductLessThanK(v, k) != e) { ok = false; printf("FAIL 713 example\n"); }
    mt19937 rng(21);
    for (int it = 0; it < 500; it++) {
        vector<int> v(rng()%10+1); for (auto& x : v) x = rng()%6+1; int k = rng()%60;
        if (Solution().numSubarrayProductLessThanK(v, k) != brute(v, k)) { ok = false; printf("FAIL 713 brute\n"); break; }
    }
    if (ok) printf("OK 713\n");
}
