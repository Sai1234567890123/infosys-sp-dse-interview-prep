// LC 1749 Maximum Absolute Sum of Any Subarray
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxAbsoluteSum(vector<int>& nums) {
        // any subarray sum is P[r] - P[l]; the largest |difference| is max prefix - min prefix
        int pre = 0, mx = 0, mn = 0;                    // empty prefix = 0
        for (int x : nums) {
            pre += x;
            mx = max(mx, pre);
            mn = min(mn, pre);
        }
        return mx - mn;
    }
};
// ---- tests ----
int brute(vector<int> &a) {
    int best = 0, n = a.size();
    for (int i = 0; i < n; i++) { int s = 0; for (int j = i; j < n; j++) { s += a[j]; best = max(best, abs(s)); } }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,-3,2,3,-4}; ok &= Solution().maxAbsoluteSum(a) == 5; }
    { vector<int> a{2,-5,1,-4,3,-2}; ok &= Solution().maxAbsoluteSum(a) == 8; }
    mt19937 rng(1749);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 21) - 10;
        if (Solution().maxAbsoluteSum(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 1749" : "FAIL 1749") << endl;
}
