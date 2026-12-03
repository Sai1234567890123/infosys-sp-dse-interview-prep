// LC 540 Single Element in a Sorted Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int singleNonDuplicate(vector<int>& nums) {
        int lo = 0, hi = nums.size() - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (mid % 2 == 1) mid--;               // make mid even: pairs start at even indices before the single
            if (nums[mid] == nums[mid + 1]) lo = mid + 2;   // pairing still intact: single is to the right
            else hi = mid;                         // pairing broken at or before mid
        }
        return nums[lo];
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{1,1,2,3,3,4,4,8,8}; if (Solution().singleNonDuplicate(a) != 2) ok = false; }
    { vector<int> a{3,3,7,7,10,11,11}; if (Solution().singleNonDuplicate(a) != 10) ok = false; }
    mt19937 rng(131);
    for (int it = 0; it < 1000 && ok; it++) {
        int k = rng() % 8; set<int> s; while ((int)s.size() < k + 1) s.insert(rng() % 50);
        vector<int> vals(s.begin(), s.end()); int single = vals[rng() % vals.size()];
        vector<int> a; for (int v : vals) { a.push_back(v); if (v != single) a.push_back(v); }
        if (Solution().singleNonDuplicate(a) != single) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 540" : "FAIL 540") << "\n";
}
