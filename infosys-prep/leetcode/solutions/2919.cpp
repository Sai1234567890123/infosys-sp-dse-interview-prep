// LC 2919 Minimum Increment Operations to Make Array Beautiful
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minIncrementOperations(vector<int>& nums, int k) {
        // Beautiful <=> every window of 3 consecutive elements has one element >= k.
        // dp = min cost so far given that index i is raised to >= k (the last "big" element).
        long long a = 0, b = 0, c = 0;          // dp[i-3], dp[i-2], dp[i-1] (0 before the array starts)
        for (int x : nums) {
            long long cur = max(0LL, (long long)k - x) + min({a, b, c});  // previous big one is 1..3 steps back
            a = b; b = c; c = cur;
        }
        return min({a, b, c});                   // the last big element must be in the last 3 positions
    }
};
// ---- tests ----
long long brute(const vector<int>& a, int k) {
    int n = a.size(); long long best = LLONG_MAX;
    for (int m = 0; m < (1 << n); m++) {
        long long cost = 0; vector<long long> v(a.begin(), a.end());
        for (int i = 0; i < n; i++) if (m >> i & 1) { cost += max(0, k - a[i]); v[i] = max<long long>(v[i], k); }
        bool good = true;
        for (int i = 0; i + 2 < n; i++) if (max({v[i], v[i + 1], v[i + 2]}) < k) good = false;
        if (good) best = min(best, cost);
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int k, long long exp) {
        long long got = Solution().minIncrementOperations(a, k);
        if (got != exp) { ok = false; cout << "FAIL 2919 got " << got << " exp " << exp << "\n"; }
    };
    chk({2,3,0,0,2}, 4, 3); chk({0,1,3,3}, 5, 2); chk({1,1,2}, 1, 0);
    mt19937 rng(97);
    for (int it = 0; it < 500; it++) {
        int n = 3 + rng() % 10, k = rng() % 10; vector<int> a(n);
        for (auto& x : a) x = rng() % 10;
        chk(a, k, brute(a, k));
    }
    { vector<int> a(100000, 0); chk(a, 1000000000, 33333LL * 1000000000LL); }  // needs long long
    cout << (ok ? "OK 2919" : "FAIL 2919") << "\n";
}
