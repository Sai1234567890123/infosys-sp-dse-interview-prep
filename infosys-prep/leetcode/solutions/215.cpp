// LC 215 Kth Largest Element in an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        // quickselect with a random pivot and 3-way partition (handles many equal values)
        int target = nums.size() - k;              // index in ascending order
        int lo = 0, hi = nums.size() - 1;
        mt19937 rng(12345);
        while (true) {
            int pivot = nums[lo + rng() % (hi - lo + 1)];
            int lt = lo, i = lo, gt = hi;          // [lo,lt) < pivot, [lt,i) == pivot, (gt,hi] > pivot
            while (i <= gt) {
                if (nums[i] < pivot) swap(nums[lt++], nums[i++]);
                else if (nums[i] > pivot) swap(nums[i], nums[gt--]);
                else i++;
            }
            if (target < lt) hi = lt - 1;          // answer among the smaller values
            else if (target > gt) lo = gt + 1;     // answer among the larger values
            else return pivot;                     // target falls in the block equal to pivot
        }
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<vector<int>> in = {{3,2,1,5,6,4},{3,2,3,1,2,4,5,5,6}}; vector<int> ks = {2,4}, out = {5,4};
    for (int i = 0; i < 2; i++) if (Solution().findKthLargest(in[i], ks[i]) != out[i]) { ok = false; cout << "FAIL 215 ex" << i + 1 << "\n"; }
    mt19937 rng(35);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 12 + 1, k = rng() % n + 1; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 11) - 5;
        vector<int> s = a; sort(s.rbegin(), s.rend());
        if (Solution().findKthLargest(a, k) != s[k - 1]) { ok = false; cout << "FAIL 215 brute\n"; }
    }
    vector<int> same(100000, 7); if (Solution().findKthLargest(same, 500) != 7) { ok = false; cout << "FAIL 215 equal\n"; }
    if (ok) cout << "OK 215\n";
}
