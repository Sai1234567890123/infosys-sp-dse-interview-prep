// LC 2740 Find the Value of the Partition
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findValueOfPartition(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int best = INT_MAX;
        // cut the sorted array between i-1 and i: nums1 = left part, nums2 = right part
        for (int i = 1; i < (int)nums.size(); i++) best = min(best, nums[i] - nums[i - 1]);
        return best;
    }
};
// ---- tests ----
int brute(vector<int> a) {
    int n = a.size(), best = INT_MAX;
    for (int m = 1; m < (1 << n) - 1; m++) {
        int mx = INT_MIN, mn = INT_MAX;
        for (int i = 0; i < n; i++) if (m >> i & 1) mx = max(mx, a[i]); else mn = min(mn, a[i]);
        best = min(best, abs(mx - mn));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,3,2,4}; ok &= Solution().findValueOfPartition(a) == 1; }
    { vector<int> a{100,1,10}; ok &= Solution().findValueOfPartition(a) == 9; }
    mt19937 rng(83);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 8; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 50;
        int b = brute(a);
        if (Solution().findValueOfPartition(a) != b) ok = false;
    }
    cout << (ok ? "OK 2740" : "FAIL 2740") << "\n";
}
