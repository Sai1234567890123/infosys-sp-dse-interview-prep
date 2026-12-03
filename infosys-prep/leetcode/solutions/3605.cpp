// LC 3605 Minimum Stability Factor of Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minStable(vector<int>& nums, int maxC) {
        int n = nums.size(), LOG = 1;
        while ((1 << LOG) <= n) LOG++;
        vector<vector<int>> sp(LOG, vector<int>(n));        // sparse table of range gcd
        sp[0] = nums;
        for (int j = 1; j < LOG; j++)
            for (int i = 0; i + (1 << j) <= n; i++)
                sp[j][i] = __gcd(sp[j - 1][i], sp[j - 1][i + (1 << (j - 1))]);
        auto rangeGcd = [&](int l, int r) {                // gcd of nums[l..r]
            int j = 31 - __builtin_clz(r - l + 1);
            return __gcd(sp[j][l], sp[j][r - (1 << j) + 1]);
        };
        // can we make every stable subarray have length <= k using <= maxC changes?
        auto ok = [&](int k) {
            int used = 0, i = 0;
            while (i + k < n) {                            // window [i, i+k] has length k+1
                if (rangeGcd(i, i + k) >= 2) {
                    if (++used > maxC) return false;
                    i = i + k + 1;                         // set nums[i+k] = 1: kills every window through it
                } else i++;
            }
            return true;
        };
        int lo = 0, hi = n;
        while (lo < hi) {                                  // smallest k that is achievable
            int mid = (lo + hi) / 2;
            if (ok(mid)) hi = mid; else lo = mid + 1;
        }
        return lo;
    }
};
// ---- tests ----
int brute(vector<int> a, int maxC) {   // try every set of changed positions (changing to 1 is best)
    int n = a.size(), best = INT_MAX;
    for (int m = 0; m < (1 << n); m++) {
        if (__builtin_popcount(m) > maxC) continue;
        vector<int> b = a; for (int i = 0; i < n; i++) if (m >> i & 1) b[i] = 1;
        int longest = 0;
        for (int i = 0; i < n; i++) { int g = 0; for (int j = i; j < n; j++) { g = __gcd(g, b[j]); if (g >= 2) longest = max(longest, j - i + 1); } }
        best = min(best, longest);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{3,5,10}; ok &= Solution().minStable(a, 1) == 1; }
    { vector<int> a{2,6,8}; ok &= Solution().minStable(a, 2) == 1; }
    { vector<int> a{2,4,9,6}; ok &= Solution().minStable(a, 1) == 2; }
    if (!ok) { cout << "FAIL 3605 examples\n"; return 0; }
    mt19937 rng(37);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 12;
        int c = rng() % (n + 1);
        if (Solution().minStable(a, c) != brute(a, c)) { cout << "FAIL 3605 brute\n"; return 0; }
    }
    cout << "OK 3605\n";
}
