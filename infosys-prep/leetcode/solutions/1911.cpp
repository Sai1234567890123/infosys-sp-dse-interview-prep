// LC 1911 Maximum Alternating Subsequence Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxAlternatingSum(vector<int>& nums) {
        // even = best sum of a subsequence with even length so far (next pick is added)
        // odd  = best sum of a subsequence with odd length so far (next pick is subtracted)
        long long even = 0, odd = LLONG_MIN / 2;
        for (int x : nums) {
            long long newOdd = max(odd, even + x);    // pick x at an even index (+x)
            long long newEven = max(even, odd - x);   // pick x at an odd index (-x)
            odd = newOdd; even = newEven;
        }
        return max(odd, even);
    }
};
// ---- tests ----
long long brute(vector<int>& a) {
    int n = a.size(); long long best = 0;
    for (int m = 1; m < (1 << n); m++) { long long s = 0; int k = 0; for (int i = 0; i < n; i++) if (m >> i & 1) { s += (k % 2 == 0) ? a[i] : -a[i]; k++; } best = max(best, s); }
    return best;
}
int main() {
    bool ok = true;
    vector<pair<vector<int>,long long>> ex = {{{4,2,5,3},7},{{5,6,7,8},8},{{6,2,1,2,4,5},10}};
    for (auto& [v, e] : ex) if (Solution().maxAlternatingSum(v) != e) { ok = false; printf("FAIL 1911 example\n"); }
    mt19937 rng(6);
    for (int it = 0; it < 500; it++) {
        vector<int> v(rng()%10+1); for (auto& x : v) x = rng()%20+1;
        if (Solution().maxAlternatingSum(v) != brute(v)) { ok = false; printf("FAIL 1911 brute\n"); break; }
    }
    if (ok) printf("OK 1911\n");
}
