// LC 2419 Longest Subarray With Maximum Bitwise AND
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        // AND never exceeds any of its operands, so the max AND is max(nums),
        // reached only by subarrays made entirely of that maximum value.
        int mx = *max_element(nums.begin(), nums.end());
        int best = 0, run = 0;
        for (int x : nums) {
            run = (x == mx) ? run + 1 : 0;
            best = max(best, run);
        }
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    { vector<int> a{1,2,3,3,2,2}; if (s.longestSubarray(a) != 2) ok = false; }
    { vector<int> a{1,2,3,4}; if (s.longestSubarray(a) != 1) ok = false; }
    mt19937 rng(32);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> a(n); for (auto &x : a) x = rng() % 8 + 1;
        int bv = -1, bl = 0;
        for (int i = 0; i < n; i++) { int v = a[i]; for (int j = i; j < n; j++) { v &= a[j]; if (v > bv || (v == bv && j - i + 1 > bl)) { bv = v; bl = j - i + 1; } } }
        if (s.longestSubarray(a) != bl) ok = false;
    }
    puts(ok ? "OK 2419" : "FAIL 2419");
}
