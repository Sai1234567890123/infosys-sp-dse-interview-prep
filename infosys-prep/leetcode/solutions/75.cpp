// LC 75 Sort Colors
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    void sortColors(vector<int>& nums) {
        // [0,lo) = 0s, [lo,mid) = 1s, (hi,n) = 2s, [mid,hi] unknown
        int lo = 0, mid = 0, hi = (int)nums.size() - 1;
        while (mid <= hi) {
            if (nums[mid] == 0) swap(nums[lo++], nums[mid++]);
            else if (nums[mid] == 1) mid++;
            else swap(nums[mid], nums[hi--]);   // don't advance mid: swapped-in value is unchecked
        }
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{2,0,2,1,1,0}; Solution().sortColors(a); ok &= a == vector<int>{0,0,1,1,2,2}; }
    { vector<int> a{2,0,1}; Solution().sortColors(a); ok &= a == vector<int>{0,1,2}; }
    mt19937 rng(75);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto &x : a) x = rng() % 3;
        vector<int> b = a; sort(b.begin(), b.end()); Solution().sortColors(a);
        if (a != b) ok = false;
    }
    cout << (ok ? "OK 75" : "FAIL 75") << "\n";
}
