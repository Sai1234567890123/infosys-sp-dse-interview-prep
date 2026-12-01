// LC 2779 Maximum Beauty of an Array After Applying Operation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumBeauty(vector<int>& nums, int k) {
        // elements can all become one value iff max - min <= 2k; order does not matter for a subsequence
        sort(nums.begin(), nums.end());
        int best = 0, l = 0;
        for (int r = 0; r < (int)nums.size(); r++) {
            while (nums[r] - nums[l] > 2 * k) l++;   // shrink until the window fits
            best = max(best, r - l + 1);
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int> a, int k) {
    int best = 0;
    for (int t = -30; t <= 60; t++) { int c = 0; for (int x : a) if (abs(x - t) <= k) c++; best = max(best, c); }
    return best;
}
int main() {
    bool ok = true;
    vector<tuple<vector<int>,int,int>> ex = {{{4,6,1,2},2,3},{{1,1,1,1},10,4}};
    for (auto& [v, k, e] : ex) if (Solution().maximumBeauty(v, k) != e) { ok = false; printf("FAIL 2779 example\n"); }
    mt19937 rng(10);
    for (int it = 0; it < 500; it++) {
        vector<int> v(rng()%10+1); for (auto& x : v) x = rng()%25; int k = rng()%6;
        auto c = v;
        if (Solution().maximumBeauty(c, k) != brute(v, k)) { ok = false; printf("FAIL 2779 brute\n"); break; }
    }
    if (ok) printf("OK 2779\n");
}
