// LC 3505 Minimum Operations to Make Elements Within K Subarrays Equal
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minOperations(vector<int>& nums, int x, int k) {
        int n = nums.size();
        // cost[i] = ops to make nums[i..i+x-1] all equal = sum of |a - median| (sliding median)
        multiset<int> lo, hi;               // lo holds the smaller half (its max is the median)
        long long sLo = 0, sHi = 0;
        auto fix = [&]() {
            while (lo.size() > hi.size() + 1) { auto it = prev(lo.end()); sLo -= *it; sHi += *it; hi.insert(*it); lo.erase(it); }
            while (lo.size() < hi.size()) { auto it = hi.begin(); sHi -= *it; sLo += *it; lo.insert(*it); hi.erase(it); }
        };
        auto add = [&](int v) {
            if (lo.empty() || v <= *prev(lo.end())) { lo.insert(v); sLo += v; } else { hi.insert(v); sHi += v; }
            fix();
        };
        auto rem = [&](int v) {
            if (v <= *prev(lo.end())) { lo.erase(lo.find(v)); sLo -= v; } else { hi.erase(hi.find(v)); sHi -= v; }
            fix();
        };
        vector<long long> cost(n - x + 1);
        for (int i = 0; i < n; i++) {
            add(nums[i]);
            if (i >= x) rem(nums[i - x]);
            if (i >= x - 1) {
                long long med = *prev(lo.end());
                cost[i - x + 1] = med * (long long)lo.size() - sLo + sHi - med * (long long)hi.size();
            }
        }
        // dp[j][i] = min cost to place j windows inside the first i elements
        const long long INF = LLONG_MAX / 4;
        vector<long long> prevRow(n + 1, 0), cur(n + 1);
        for (int j = 1; j <= k; j++) {
            fill(cur.begin(), cur.end(), INF);
            for (int i = 1; i <= n; i++) {
                cur[i] = cur[i - 1];                                   // element i-1 not used by a window
                if (i >= x && prevRow[i - x] < INF) cur[i] = min(cur[i], prevRow[i - x] + cost[i - x]);   // window ends at i-1
            }
            swap(prevRow, cur);
        }
        return prevRow[n];
    }
};
// ---- tests ----
long long brute(vector<int>& a, int x, int k) {   // O(n^2 k) DP with direct window costs
    int n = a.size(); vector<long long> c(n - x + 1);
    for (int i = 0; i + x <= n; i++) { long long best = LLONG_MAX; for (int t = i; t < i + x; t++) { long long s = 0; for (int u = i; u < i + x; u++) s += llabs((long long)a[u] - a[t]); best = min(best, s); } c[i] = best; }
    // recursive: f(i, j) = min ops using elements from i with j windows left
    vector<vector<long long>> f(n + 2, vector<long long>(k + 1, LLONG_MAX / 4));
    for (int i = n; i >= 0; i--) for (int j = 0; j <= k; j++) {
        if (j == 0) { f[i][j] = 0; continue; }
        long long r = (i + 1 <= n) ? f[i + 1][j] : LLONG_MAX / 4;
        if (i + x <= n) r = min(r, c[i] + f[i + x][j - 1]);
        f[i][j] = r;
    }
    return f[0][k];
}
int main() {
    bool ok = true;
    { vector<int> a{5,-2,1,3,7,3,6,4,-1}; ok &= Solution().minOperations(a, 3, 2) == 8; }
    { vector<int> a{9,-2,-2,-2,1,5}; ok &= Solution().minOperations(a, 2, 2) == 3; }
    if (!ok) { cout << "FAIL 3505 examples\n"; return 0; }
    mt19937 rng(29);
    for (int it = 0; it < 500; it++) {
        int n = 2 + rng() % 14; vector<int> a(n); for (auto &v : a) v = (int)(rng() % 21) - 10;
        int x = 2 + rng() % (n - 1); int kmax = n / x; int k = 1 + rng() % kmax;
        if (Solution().minOperations(a, x, k) != brute(a, x, k)) { cout << "FAIL 3505 brute\n"; return 0; }
    }
    cout << "OK 3505\n";
}
