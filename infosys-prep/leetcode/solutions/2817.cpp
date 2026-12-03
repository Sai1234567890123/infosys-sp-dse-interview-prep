// LC 2817 Minimum Absolute Difference Between Elements With Constraint
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minAbsoluteDifference(vector<int>& nums, int x) {
        int n = nums.size(), best = INT_MAX;
        set<int> seen;                                       // values at indices <= j - x
        for (int j = x; j < n; j++) {
            seen.insert(nums[j - x]);                        // index j-x just became far enough from j
            auto it = seen.lower_bound(nums[j]);             // closest value >= nums[j]
            if (it != seen.end()) best = min(best, *it - nums[j]);
            if (it != seen.begin()) best = min(best, nums[j] - *prev(it));   // closest value < nums[j]
            if (best == 0) break;
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& a, int x) { int b = INT_MAX; for (int i = 0; i < (int)a.size(); i++) for (int j = i + x; j < (int)a.size(); j++) b = min(b, abs(a[i] - a[j])); return b; }
int main() {
    bool ok = true;
    vector<int> a{4,3,2,4}, b{5,3,2,10,15}, c{1,2,3,4};
    ok &= Solution().minAbsoluteDifference(a, 2) == 0;
    ok &= Solution().minAbsoluteDifference(b, 1) == 1;
    ok &= Solution().minAbsoluteDifference(c, 3) == 3;
    mt19937 rng(14);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10, x = rng() % n; vector<int> v(n); for (auto &y : v) y = 1 + rng() % 50;
        if (Solution().minAbsoluteDifference(v, x) != brute(v, x)) ok = false;
    }
    cout << (ok ? "OK 2817" : "FAIL 2817") << "\n";
}
