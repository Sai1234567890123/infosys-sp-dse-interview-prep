// LC 81 Search in Rotated Sorted Array II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool search(vector<int>& nums, int target) {
        int lo = 0, hi = nums.size() - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] == target) return true;
            if (nums[lo] == nums[mid] && nums[mid] == nums[hi]) {   // duplicates hide the sorted half
                lo++; hi--;                        // safe: neither end is the target
                continue;
            }
            if (nums[lo] <= nums[mid]) {           // left half [lo..mid] is sorted
                if (nums[lo] <= target && target < nums[mid]) hi = mid - 1;
                else lo = mid + 1;
            } else {                               // right half [mid..hi] is sorted
                if (nums[mid] < target && target <= nums[hi]) lo = mid + 1;
                else hi = mid - 1;
            }
        }
        return false;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{2,5,6,0,0,1,2}; if (Solution().search(a, 0) != true) ok = false; }
    { vector<int> a{2,5,6,0,0,1,2}; if (Solution().search(a, 3) != false) ok = false; }
    mt19937 rng(109);
    for (int it = 0; it < 1000 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto &x : a) x = rng() % 5; sort(a.begin(), a.end());
        rotate(a.begin(), a.begin() + rng() % n, a.end());
        int t = rng() % 6;
        if (Solution().search(a, t) != (find(a.begin(), a.end(), t) != a.end())) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 81" : "FAIL 81") << "\n";
}
