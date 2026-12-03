// LC 1775 Equal Sum Arrays With Minimum Number of Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(vector<int>& nums1, vector<int>& nums2) {
        int s1 = accumulate(nums1.begin(), nums1.end(), 0);
        int s2 = accumulate(nums2.begin(), nums2.end(), 0);
        if (s1 > s2) return minOperations(nums2, nums1);   // make nums1 the smaller-sum array
        int diff = s2 - s1;
        // gain[g] = how many single changes can close the gap by g (1..5)
        int gain[6] = {};
        for (int x : nums1) gain[6 - x]++;     // raise a small-side value up to 6
        for (int x : nums2) gain[x - 1]++;     // lower a big-side value down to 1
        int ops = 0;
        for (int g = 5; g >= 1 && diff > 0; g--) {    // biggest gains first
            int use = min(gain[g], (diff + g - 1) / g);
            ops += use;
            diff -= use * g;
        }
        return diff > 0 ? -1 : ops;            // still a gap -> impossible
    }
};
// ---- tests ----
int brute(vector<int> a, vector<int> b) {      // try every set of changed positions
    int n1 = a.size(), n = n1 + b.size(), best = INT_MAX;
    for (int m = 0; m < (1 << n); m++) {
        int f1 = 0, f2 = 0, c1 = 0, c2 = 0;
        for (int i = 0; i < n; i++) {
            bool ch = m >> i & 1;
            if (i < n1) { if (ch) c1++; else f1 += a[i]; }
            else { if (ch) c2++; else f2 += b[i - n1]; }
        }
        if (max(f1 + c1, f2 + c2) <= min(f1 + 6 * c1, f2 + 6 * c2)) best = min(best, c1 + c2);
    }
    return best == INT_MAX ? -1 : best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,4,5,6}, b{1,1,2,2,2,2}; ok &= Solution().minOperations(a, b) == 3; }
    { vector<int> a{1,1,1,1,1,1,1}, b{6}; ok &= Solution().minOperations(a, b) == -1; }
    { vector<int> a{6,6}, b{1}; ok &= Solution().minOperations(a, b) == 3; }
    mt19937 rng(97);
    for (int it = 0; it < 400 && ok; it++) {
        int n1 = 1 + rng() % 5, n2 = 1 + rng() % 5; vector<int> a(n1), b(n2);
        for (auto& x : a) x = 1 + rng() % 6;
        for (auto& x : b) x = 1 + rng() % 6;
        if (rng() % 3 == 0) { a.assign(n1, 1); b.assign(n2, 6); }
        auto a2 = a, b2 = b;
        if (Solution().minOperations(a2, b2) != brute(a, b)) { ok = false; cout << "FAIL 1775 case\n"; }
    }
    cout << (ok ? "OK 1775" : "FAIL 1775") << "\n";
}
