// LC 3574 Maximize Subarray GCD Score
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxGCDScore(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> tz(n);                          // power of two in each element
        for (int i = 0; i < n; i++) tz[i] = __builtin_ctz(nums[i]);
        long long best = 0;
        for (int l = 0; l < n; l++) {
            long long g = 0;
            int minTz = INT_MAX, cntMin = 0;        // smallest power of two in [l..r] and how many reach it
            for (int r = l; r < n; r++) {
                g = gcd(g, (long long)nums[r]);
                if (tz[r] < minTz) { minTz = tz[r]; cntMin = 1; }
                else if (tz[r] == minTz) cntMin++;
                // doubling can at most double the gcd; it does iff every element with the
                // minimal power of two gets doubled, which needs cntMin <= k operations
                long long score = (long long)(r - l + 1) * g * (cntMin <= k ? 2 : 1);
                best = max(best, score);
            }
        }
        return best;
    }
};
// ---- tests ----
long long brute(const vector<int>& a, int k) {
    int n = a.size(); long long best = 0;
    for (int m = 0; m < (1 << n); m++) {
        if (__builtin_popcount(m) > k) continue;
        vector<long long> b(n); for (int i = 0; i < n; i++) b[i] = (long long)a[i] * ((m >> i & 1) ? 2 : 1);
        for (int l = 0; l < n; l++) { long long g = 0; for (int r = l; r < n; r++) { g = gcd(g, b[r]); best = max(best, g * (r - l + 1)); } }
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{2,4}; ok &= Solution().maxGCDScore(a, 1) == 8; }
    { vector<int> a{3,5,7}; ok &= Solution().maxGCDScore(a, 2) == 14; }
    { vector<int> a{5,5,5}; ok &= Solution().maxGCDScore(a, 1) == 15; }
    mt19937 rng(89);
    int vals[] = {1,2,3,4,6,8,12,16,24,5,10,20,7};
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8, k = 1 + rng() % n; vector<int> a(n); for (auto &x : a) x = vals[rng() % 13];
        if (Solution().maxGCDScore(a, k) != brute(a, k)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3574" : "FAIL 3574") << "\n";
}
