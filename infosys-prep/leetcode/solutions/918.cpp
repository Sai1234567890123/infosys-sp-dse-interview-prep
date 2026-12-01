// LC 918 Maximum Sum Circular Subarray
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSubarraySumCircular(vector<int>& nums) {
        int total = 0, curMax = 0, bestMax = INT_MIN, curMin = 0, bestMin = INT_MAX;
        for (int x : nums) {
            curMax = max(curMax + x, x); bestMax = max(bestMax, curMax);   // Kadane for max
            curMin = min(curMin + x, x); bestMin = min(bestMin, curMin);   // Kadane for min
            total += x;
        }
        // wrap-around answer = total - (min middle part); invalid if all numbers are negative
        return bestMax < 0 ? bestMax : max(bestMax, total - bestMin);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{1,-2,3,-2}; ok &= Solution().maxSubarraySumCircular(a) == 3; }
    { vector<int> a{5,-3,5}; ok &= Solution().maxSubarraySumCircular(a) == 10; }
    { vector<int> a{-3,-2,-3}; ok &= Solution().maxSubarraySumCircular(a) == -2; }
    mt19937 rng(918);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 21) - 10;
        int e = INT_MIN;
        for (int i = 0; i < n; i++) { int s = 0; for (int L = 1; L <= n; L++) { s += a[(i + L - 1) % n]; e = max(e, s); } }
        if (Solution().maxSubarraySumCircular(a) != e) { ok = false; cout << "FAIL 918 brute\n"; }
    }
    cout << (ok ? "OK 918" : "FAIL 918") << "\n";
}
