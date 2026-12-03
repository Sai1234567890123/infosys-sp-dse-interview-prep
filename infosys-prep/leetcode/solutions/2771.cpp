// LC 2771 Longest Non-decreasing Subarray From Two Arrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxNonDecreasingLength(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        int d1 = 1, d2 = 1, best = 1;   // longest run ending at i-1 that ends with nums1 / nums2 value
        for (int i = 1; i < n; i++) {
            int n1 = 1, n2 = 1;
            // extend from whichever previous choice is <= the current value
            if (nums1[i - 1] <= nums1[i]) n1 = max(n1, d1 + 1);
            if (nums2[i - 1] <= nums1[i]) n1 = max(n1, d2 + 1);
            if (nums1[i - 1] <= nums2[i]) n2 = max(n2, d1 + 1);
            if (nums2[i - 1] <= nums2[i]) n2 = max(n2, d2 + 1);
            d1 = n1; d2 = n2;
            best = max({best, d1, d2});
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& a, vector<int>& b) {
    int n = a.size(), best = 0;
    for (int m = 0; m < (1 << n); m++) {
        int run = 0, prev = INT_MIN;
        for (int i = 0; i < n; i++) {
            int v = (m >> i & 1) ? b[i] : a[i];
            run = (v >= prev) ? run + 1 : 1; prev = v; best = max(best, run);
        }
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{2,3,1}, b{1,2,1}; ok &= Solution().maxNonDecreasingLength(a, b) == 2; }
    { vector<int> a{1,3,2,1}, b{2,2,3,4}; ok &= Solution().maxNonDecreasingLength(a, b) == 4; }
    { vector<int> a{1,1}, b{2,2}; ok &= Solution().maxNonDecreasingLength(a, b) == 2; }
    mt19937 rng(131);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n), b(n);
        for (auto& x : a) x = 1 + rng() % 6;
        for (auto& x : b) x = 1 + rng() % 6;
        if (Solution().maxNonDecreasingLength(a, b) != brute(a, b)) { ok = false; cout << "FAIL 2771 case\n"; }
    }
    cout << (ok ? "OK 2771" : "FAIL 2771") << "\n";
}
