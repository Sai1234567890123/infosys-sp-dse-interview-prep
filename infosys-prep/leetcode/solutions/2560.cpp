// LC 2560 House Robber IV
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minCapability(vector<int>& nums, int k) {
        // can we rob k non-adjacent houses using only houses with money <= cap?
        auto enough = [&](int cap) {
            int cnt = 0;
            for (int i = 0; i < (int)nums.size(); i++)
                if (nums[i] <= cap) { cnt++; i++; }  // greedy: take the earliest allowed house, skip its neighbour
            return cnt >= k;
        };
        int lo = *min_element(nums.begin(), nums.end()), hi = *max_element(nums.begin(), nums.end());
        while (lo < hi) {                            // smallest cap that works (monotone in cap)
            int mid = lo + (hi - lo) / 2;
            if (enough(mid)) hi = mid; else lo = mid + 1;
        }
        return lo;
    }
};
// ---- tests ----
int brute(const vector<int>& a, int k) {
    int n = a.size(), best = INT_MAX;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (mask & (mask >> 1)) continue;            // adjacent houses
        if (__builtin_popcount(mask) < k) continue;
        int cap = 0; for (int i = 0; i < n; i++) if (mask >> i & 1) cap = max(cap, a[i]);
        best = min(best, cap);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{2,3,5,9}; ok &= Solution().minCapability(a, 2) == 5; }
    { vector<int> a{2,7,9,3,1}; ok &= Solution().minCapability(a, 2) == 2; }
    if (!ok) { cout << "FAIL 2560 examples\n"; return 0; }
    mt19937 rng(151);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 12, k = 1 + rng() % ((n + 1) / 2); vector<int> a(n); for (auto& x : a) x = 1 + rng() % 20;
        if (Solution().minCapability(a, k) != brute(a, k)) { cout << "FAIL 2560 brute\n"; return 0; }
    }
    cout << "OK 2560\n";
}
