// LC 3196 Maximize Total Cost of Alternating Subarrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumTotalCost(vector<int>& nums) {
        const long long NEG = LLONG_MIN / 4;
        // plus  = best total so far if nums[i] gets a + sign (it may start a new subarray)
        // minus = best total so far if nums[i] gets a - sign (only right after a + element)
        long long plus = nums[0], minus = NEG;
        for (int i = 1; i < (int)nums.size(); i++) {
            long long np = max(plus, minus) + nums[i];   // start a new subarray, or continue after a '-'
            long long nm = plus - nums[i];               // continue after a '+'
            plus = np; minus = nm;
        }
        return max(plus, minus);
    }
};
// ---- tests ----
long long brute(vector<int> a) {
    int n = a.size(); long long best = LLONG_MIN;
    for (int mask = 0; mask < (1 << (n - 1)); mask++) {   // bit i = cut after index i
        long long tot = 0; int start = 0;
        for (int i = 0; i < n; i++) {
            tot += ((i - start) % 2 == 0) ? a[i] : -(long long)a[i];
            if (i < n - 1 && (mask >> i & 1)) start = i + 1;
        }
        best = max(best, tot);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,-2,3,4}; ok &= Solution().maximumTotalCost(a) == 10; }
    { vector<int> a{1,-1,1,-1}; ok &= Solution().maximumTotalCost(a) == 4; }
    { vector<int> a{0}; ok &= Solution().maximumTotalCost(a) == 0; }
    { vector<int> a{1,-1}; ok &= Solution().maximumTotalCost(a) == 2; }
    mt19937 rng(3196);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n);
        for (auto &x : a) x = (int)(rng() % 21) - 10;
        if (Solution().maximumTotalCost(a) != brute(a)) { ok = false; cout << "FAIL 3196 brute\n"; }
    }
    cout << (ok ? "OK 3196" : "FAIL 3196") << "\n";
}
