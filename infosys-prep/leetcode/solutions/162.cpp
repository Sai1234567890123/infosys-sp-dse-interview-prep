// LC 162 Find Peak Element
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findPeakElement(vector<int>& nums) {
        int lo = 0, hi = nums.size() - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] < nums[mid + 1]) lo = mid + 1;   // going uphill to the right: a peak exists there
            else hi = mid;                                  // downhill: mid itself or something left is a peak
        }
        return lo;
    }
};
// ---- tests ----
bool isPeak(const vector<int>& a, int i) {
    int n = a.size();
    if (i < 0 || i >= n) return false;
    return (i == 0 || a[i] > a[i - 1]) && (i == n - 1 || a[i] > a[i + 1]);
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,1}; if (Solution().findPeakElement(a) != 2) ok = false; }
    { vector<int> a{1,2,1,3,5,6,4}; int r = Solution().findPeakElement(a); if (r != 1 && r != 5) ok = false; }
    { vector<int> a{INT_MIN}; if (Solution().findPeakElement(a) != 0) ok = false; }
    mt19937 rng(113);
    for (int it = 0; it < 1000 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); a[0] = rng() % 10;
        for (int i = 1; i < n; i++) { do a[i] = rng() % 10; while (a[i] == a[i - 1]); }   // neighbours differ
        if (!isPeak(a, Solution().findPeakElement(a))) { ok = false; cout << "not a peak\n"; }
    }
    cout << (ok ? "OK 162" : "FAIL 162") << "\n";
}
