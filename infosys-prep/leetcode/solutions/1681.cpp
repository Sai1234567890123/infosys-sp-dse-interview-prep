// LC 1681 Minimum Incompatibility
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumIncompatibility(vector<int>& nums, int k) {
        int n = nums.size(), sz = n / k, full = (1 << n) - 1;
        const int INF = INT_MAX / 2;
        // cost[mask] = max - min of a valid group (exactly sz distinct values), else -1
        vector<int> cost(1 << n, -1);
        for (int mask = 0; mask <= full; mask++) {
            if (__builtin_popcount(mask) != sz) continue;
            int seen = 0, lo = INT_MAX, hi = INT_MIN; bool good = true;
            for (int i = 0; i < n && good; i++) if (mask >> i & 1) {
                if (seen >> nums[i] & 1) good = false;      // duplicate value in the group
                seen |= 1 << nums[i];
                lo = min(lo, nums[i]); hi = max(hi, nums[i]);
            }
            if (good) cost[mask] = hi - lo;
        }
        // dp[used] = min total for the elements already grouped
        vector<int> dp(1 << n, INF);
        dp[0] = 0;
        for (int used = 0; used < full; used++) {
            if (dp[used] == INF || __builtin_popcount(used) % sz) continue;
            int rest = full ^ used;
            int low = rest & -rest;                         // the next group must contain this element
            for (int sub = rest; sub; sub = (sub - 1) & rest)   // avoids counting the same split twice
                if ((sub & low) && cost[sub] >= 0)
                    dp[used | sub] = min(dp[used | sub], dp[used] + cost[sub]);
        }
        return dp[full] == INF ? -1 : dp[full];
    }
};
// ---- tests ----
int bestB; vector<vector<int>> grp;
void go(const vector<int>& a, int i, int sz) {
    if (i == (int)a.size()) { int s = 0; for (auto& g : grp) s += *max_element(g.begin(), g.end()) - *min_element(g.begin(), g.end()); bestB = min(bestB, s); return; }
    for (auto& g : grp) if ((int)g.size() < sz && find(g.begin(), g.end(), a[i]) == g.end()) { g.push_back(a[i]); go(a, i + 1, sz); g.pop_back(); }
}
int brute(const vector<int>& a, int k) { bestB = INT_MAX; grp.assign(k, {}); go(a, 0, a.size() / k); return bestB == INT_MAX ? -1 : bestB; }
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,2,1,4},{6,3,8,1,3,1,2,2},{5,3,3,6,3,3}}; vector<int> ks = {2,4,3}, out = {4,6,-1};
    for (int i = 0; i < 3; i++) if (Solution().minimumIncompatibility(in[i], ks[i]) != out[i]) { ok = false; cout << "FAIL 1681 ex" << i + 1 << "\n"; }
    mt19937 rng(1681);
    for (int it = 0; it < 300 && ok; it++) {
        int n = rng() % 9 + 1; vector<int> ds; for (int d = 1; d <= n; d++) if (n % d == 0) ds.push_back(d);
        int k = ds[rng() % ds.size()]; vector<int> a(n); for (auto& x : a) x = rng() % n + 1;
        if (Solution().minimumIncompatibility(a, k) != brute(a, k)) { ok = false; cout << "FAIL 1681 brute\n"; }
    }
    vector<int> big = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16};
    auto t0 = clock(); Solution().minimumIncompatibility(big, 2); if (clock() - t0 > 2 * CLOCKS_PER_SEC) { ok = false; cout << "FAIL 1681 slow\n"; }
    if (ok) cout << "OK 1681\n";
}
