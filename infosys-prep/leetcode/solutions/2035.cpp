// LC 2035 Partition Array Into Two Arrays to Minimize Sum Difference
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumDifference(vector<int>& nums) {
        int n = nums.size() / 2;
        long long total = accumulate(nums.begin(), nums.end(), 0LL);
        // left[k] = sums of size-k subsets of the first half; right[k] = TWICE the sums for the second half
        vector<vector<long long>> left(n + 1), right(n + 1);
        for (int mask = 0; mask < (1 << n); mask++) {
            long long sl = 0, sr = 0;
            for (int i = 0; i < n; i++)
                if (mask >> i & 1) { sl += nums[i]; sr += nums[n + i]; }
            int k = __builtin_popcount(mask);
            left[k].push_back(sl);
            right[k].push_back(2 * sr);
        }
        for (auto &v : right) sort(v.begin(), v.end());
        long long best = LLONG_MAX;
        for (int k = 0; k <= n; k++) {             // k from the left half, n-k from the right half
            auto &R = right[n - k];
            for (long long sl : left[k]) {
                // first array sum s = sl + sr, difference = |total - 2*sl - 2*sr|: want 2*sr near need
                long long need = total - 2 * sl;
                auto it = lower_bound(R.begin(), R.end(), need);   // closest value is here or just before
                if (it != R.end()) best = min(best, llabs(need - *it));
                if (it != R.begin()) best = min(best, llabs(need - *prev(it)));
            }
        }
        return (int)best;
    }
};
// ---- tests ----
long long brute(const vector<int>& a) {
    int m = a.size(), n = m / 2; long long tot = accumulate(a.begin(), a.end(), 0LL), best = LLONG_MAX;
    for (int mask = 0; mask < (1 << m); mask++) if (__builtin_popcount(mask) == n) {
        long long s = 0; for (int i = 0; i < m; i++) if (mask >> i & 1) s += a[i];
        best = min(best, llabs(tot - 2 * s));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{3,9,7,3}; if (Solution().minimumDifference(a) != 2) ok = false; }
    { vector<int> a{-36,36}; if (Solution().minimumDifference(a) != 72) ok = false; }
    { vector<int> a{2,-1,0,4,-2,-9}; if (Solution().minimumDifference(a) != 0) ok = false; }
    mt19937 rng(157);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 5; vector<int> a(2 * n);
        for (auto &x : a) x = (int)(rng() % 41) - 20;
        if (it % 4 == 0) for (auto &x : a) x = (int)(rng() % 20000001) - 10000000;
        if (brute(a) != Solution().minimumDifference(a)) { ok = false; cout << "mismatch\n"; }
    }
    { vector<int> a(30); for (auto &x : a) x = (int)(rng() % 20000001) - 10000000; Solution().minimumDifference(a); }   // max size runs
    cout << (ok ? "OK 2035" : "FAIL 2035") << "\n";
}
