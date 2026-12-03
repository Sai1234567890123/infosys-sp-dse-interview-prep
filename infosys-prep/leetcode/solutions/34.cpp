// LC 34 Find First and Last Position of Element in Sorted Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // first index with nums[i] >= x (n if none): classic lower bound
    int lowerBound(const vector<int>& nums, long long x) {
        int lo = 0, hi = nums.size();              // answer lies in [lo, hi]
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] >= x) hi = mid; else lo = mid + 1;
        }
        return lo;
    }
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        int first = lowerBound(nums, target);
        if (first == (int)nums.size() || nums[first] != target) return {-1, -1};
        int last = lowerBound(nums, (long long)target + 1) - 1;   // just before the first bigger value
        return {first, last};
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{5,7,7,8,8,10}; if (Solution().searchRange(a, 8) != vector<int>{3,4}) ok = false; }
    { vector<int> a{5,7,7,8,8,10}; if (Solution().searchRange(a, 6) != vector<int>{-1,-1}) ok = false; }
    { vector<int> a{}; if (Solution().searchRange(a, 0) != vector<int>{-1,-1}) ok = false; }
    mt19937 rng(107);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 12; vector<int> a(n); for (auto &x : a) x = rng() % 6; sort(a.begin(), a.end());
        int t = rng() % 7; vector<int> e{-1, -1};
        for (int i = 0; i < n; i++) if (a[i] == t) { if (e[0] == -1) e[0] = i; e[1] = i; }
        if (Solution().searchRange(a, t) != e) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 34" : "FAIL 34") << "\n";
}
