// LC 154 Find Minimum in Rotated Sorted Array II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findMin(vector<int>& nums) {
        int lo = 0, hi = nums.size() - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] < nums[hi]) hi = mid;          // mid..hi is sorted, the minimum is at mid or left of it
            else if (nums[mid] > nums[hi]) lo = mid + 1; // the drop (minimum) is right of mid
            else hi--;                                   // equal: can't tell, but nums[hi] has a copy at mid, drop it
        }
        return nums[lo];
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{1,3,5}; ok &= Solution().findMin(a) == 1; }
    { vector<int> a{2,2,2,0,1}; ok &= Solution().findMin(a) == 0; }
    mt19937 rng(32);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 9; vector<int> a(n); for (auto &x : a) x = rng() % 4; sort(a.begin(), a.end());
        rotate(a.begin(), a.begin() + rng() % n, a.end());
        if (Solution().findMin(a) != *min_element(a.begin(), a.end())) ok = false;
    }
    cout << (ok ? "OK 154" : "FAIL 154") << "\n";
}
