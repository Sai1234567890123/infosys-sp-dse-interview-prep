// LC 33 Search in Rotated Sorted Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int search(vector<int>& nums, int target) {
        int lo = 0, hi = nums.size() - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] == target) return mid;
            if (nums[lo] <= nums[mid]) {                       // left half [lo..mid] is sorted
                if (nums[lo] <= target && target < nums[mid]) hi = mid - 1;
                else lo = mid + 1;
            } else {                                           // right half [mid..hi] is sorted
                if (nums[mid] < target && target <= nums[hi]) lo = mid + 1;
                else hi = mid - 1;
            }
        }
        return -1;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<vector<int>> in = {{4,5,6,7,0,1,2},{4,5,6,7,0,1,2},{1}}; vector<int> tg = {0,3,0}, out = {4,-1,-1};
    for (int i = 0; i < 3; i++) if (Solution().search(in[i], tg[i]) != out[i]) { ok = false; cout << "FAIL 33 ex" << i + 1 << "\n"; }
    mt19937 rng(13);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 10 + 1; set<int> s; while ((int)s.size() < n) s.insert(rng() % 30);
        vector<int> a(s.begin(), s.end()); rotate(a.begin(), a.begin() + rng() % n, a.end());
        int t = rng() % 30; int e = find(a.begin(), a.end(), t) - a.begin(); if (e == n) e = -1;
        if (Solution().search(a, t) != e) { ok = false; cout << "FAIL 33 brute\n"; }
    }
    if (ok) cout << "OK 33\n";
}
