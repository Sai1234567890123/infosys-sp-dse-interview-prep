// LC 4 Median of Two Sorted Arrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        if (nums1.size() > nums2.size()) return findMedianSortedArrays(nums2, nums1);   // search the shorter one
        int m = nums1.size(), n = nums2.size(), half = (m + n + 1) / 2;
        // Choose i elements from nums1 and half-i from nums2 for the left half.
        // It is correct when every left element <= every right element.
        int lo = 0, hi = m;
        while (lo <= hi) {
            int i = (lo + hi) / 2, j = half - i;
            int aL = i > 0 ? nums1[i-1] : INT_MIN, aR = i < m ? nums1[i] : INT_MAX;
            int bL = j > 0 ? nums2[j-1] : INT_MIN, bR = j < n ? nums2[j] : INT_MAX;
            if (aL > bR) hi = i - 1;                // took too many from nums1
            else if (bL > aR) lo = i + 1;           // took too few from nums1
            else {
                int leftMax = max(aL, bL);
                if ((m + n) % 2 == 1) return leftMax;
                return (leftMax + (double)min(aR, bR)) / 2.0;
            }
        }
        return 0.0;                                 // not reached for valid input
    }
};
// ---- tests ----
double brute(vector<int> a, vector<int>& b) { a.insert(a.end(), b.begin(), b.end()); sort(a.begin(), a.end()); int s = a.size(); return s % 2 ? a[s/2] : (a[s/2-1] + (double)a[s/2]) / 2; }
int main() {
    bool ok = true;
    { vector<int> a{1,3}, b{2}; ok &= fabs(Solution().findMedianSortedArrays(a, b) - 2.0) < 1e-9; }
    { vector<int> a{1,2}, b{3,4}; ok &= fabs(Solution().findMedianSortedArrays(a, b) - 2.5) < 1e-9; }
    mt19937 rng(31);
    for (int it = 0; it < 500 && ok; it++) {
        int m = rng() % 7, n = rng() % 7; if (m + n == 0) n = 1;
        vector<int> a(m), b(n); for (auto &x : a) x = (int)(rng() % 21) - 10; for (auto &x : b) x = (int)(rng() % 21) - 10;
        sort(a.begin(), a.end()); sort(b.begin(), b.end());
        if (fabs(Solution().findMedianSortedArrays(a, b) - brute(a, b)) > 1e-9) ok = false;
    }
    cout << (ok ? "OK 4" : "FAIL 4") << "\n";
}
