// LC 153 Find Minimum in Rotated Sorted Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findMin(vector<int>& nums) {
        int lo = 0, hi = nums.size() - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] > nums[hi]) lo = mid + 1; // the drop (minimum) is right of mid
            else hi = mid;                          // mid..hi sorted: minimum is mid or left of it
        }
        return nums[lo];
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<vector<int>> in = {{3,4,5,1,2},{4,5,6,7,0,1,2},{11,13,15,17}}; vector<int> out = {1,0,11};
    for (int i = 0; i < 3; i++) if (Solution().findMin(in[i]) != out[i]) { ok = false; cout << "FAIL 153 ex" << i + 1 << "\n"; }
    mt19937 rng(14);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 10 + 1; set<int> s; while ((int)s.size() < n) s.insert((int)(rng() % 40) - 20);
        vector<int> a(s.begin(), s.end()); rotate(a.begin(), a.begin() + rng() % n, a.end());
        if (Solution().findMin(a) != *min_element(a.begin(), a.end())) { ok = false; cout << "FAIL 153 brute\n"; }
    }
    if (ok) cout << "OK 153\n";
}
