// LC 2708 Maximum Strength of a Group
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxStrength(vector<int>& nums) {
        if (nums.size() == 1) return nums[0];      // must pick the only element
        long long prod = 1;
        int used = 0, negCount = 0, maxNeg = INT_MIN;   // maxNeg = negative closest to zero
        for (int x : nums) {
            if (x == 0) continue;                  // zeros never help a nonzero product
            prod *= x; used++;
            if (x < 0) { negCount++; maxNeg = max(maxNeg, x); }
        }
        if (negCount % 2 == 1) { prod /= maxNeg; used--; }   // drop the smallest-magnitude negative
        if (used == 0) return 0;                   // nothing positive left: best is a group with a 0
        return prod;
    }
};
// ---- tests ----
long long brute(vector<int>& a) {
    int n = a.size(); long long best = LLONG_MIN;
    for (int m = 1; m < (1 << n); m++) { long long p = 1; for (int i = 0; i < n; i++) if (m >> i & 1) p *= a[i]; best = max(best, p); }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{3,-1,-5,2,5,-9}; ok &= Solution().maxStrength(a) == 1350; }
    { vector<int> a{-4,-5,-4}; ok &= Solution().maxStrength(a) == 20; }
    mt19937 rng(157);
    for (int it = 0; it < 2000 && ok; it++) {
        int n = 1 + rng() % 13; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 19) - 9;
        if (rng() % 3 == 0) for (auto& x : a) if (x > 0) x = rng() % 2 ? 0 : -x;   // more negatives/zeros
        if (Solution().maxStrength(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 2708" : "FAIL 2708") << "\n";
}
