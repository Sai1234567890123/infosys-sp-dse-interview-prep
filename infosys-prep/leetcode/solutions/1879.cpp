// LC 1879 Minimum XOR Sum of Two Arrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumXORSum(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        // dp[mask] = min cost when nums1[0..k-1] (k = popcount(mask)) are matched to the nums2 indices in mask
        vector<int> dp(1 << n, INT_MAX);
        dp[0] = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            if (dp[mask] == INT_MAX) continue;
            int i = __builtin_popcount(mask);            // next nums1 element to place
            if (i == n) continue;
            for (int j = 0; j < n; j++)
                if (!(mask >> j & 1))
                    dp[mask | 1 << j] = min(dp[mask | 1 << j], dp[mask] + (nums1[i] ^ nums2[j]));
        }
        return dp[(1 << n) - 1];
    }
};
// ---- tests ----
int brute(vector<int> a, vector<int> b) {
    sort(b.begin(), b.end()); int best = INT_MAX;
    do { int s = 0; for (size_t i = 0; i < a.size(); i++) s += a[i] ^ b[i]; best = min(best, s); } while (next_permutation(b.begin(), b.end()));
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2}, b{2,3}; ok &= Solution().minimumXORSum(a, b) == 2; }
    { vector<int> a{1,0,3}, b{5,3,4}; ok &= Solution().minimumXORSum(a, b) == 8; }
    mt19937 rng(26);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 7; vector<int> a(n), b(n); for (auto& x : a) x = rng() % 10000001; for (auto& x : b) x = rng() % (it % 2 ? 16 : 10000001);
        if (Solution().minimumXORSum(a, b) != brute(a, b)) ok = false;
    }
    { vector<int> a(14), b(14); for (int i = 0; i < 14; i++) { a[i] = 10000000 - i; b[i] = 10000000 - 2 * i; } ok &= Solution().minimumXORSum(a, b) >= 0; }
    cout << (ok ? "OK 1879" : "FAIL 1879") << "\n";
}
