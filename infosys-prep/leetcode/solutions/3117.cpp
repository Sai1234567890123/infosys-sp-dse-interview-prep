// LC 3117 Minimum Sum of Values by Dividing Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumValueSum(vector<int>& nums, vector<int>& andValues) {
        int n = nums.size(), m = andValues.size();
        const int INF = INT_MAX / 2;
        int LOG = 1; while ((1 << LOG) <= n + 1) LOG++;
        // prev[l] = min cost to split nums[0..l-1] into the groups handled so far
        vector<int> prev(n + 1, INF);
        prev[0] = 0;
        for (int j = 0; j < m; j++) {
            // sparse table over prev for range-minimum queries
            vector<vector<int>> sp(LOG, vector<int>(n + 1));
            sp[0] = prev;
            for (int b = 1; b < LOG; b++)
                for (int i = 0; i + (1 << b) <= n + 1; i++)
                    sp[b][i] = min(sp[b - 1][i], sp[b - 1][i + (1 << (b - 1))]);
            auto rmq = [&](int a, int b) {
                int lg = 31 - __builtin_clz(b - a + 1);
                return min(sp[lg][a], sp[lg][b - (1 << lg) + 1]);
            };
            vector<int> cur(n + 1, INF);
            vector<pair<int, int>> ands;           // (AND of nums[l..e], smallest l giving it), l decreasing
            for (int e = 0; e < n; e++) {
                vector<pair<int, int>> nx{{nums[e], e}};
                for (auto [v, l] : ands) {
                    int w = v & nums[e];
                    if (w == nx.back().first) nx.back().second = l;   // same value: widen its range of l
                    else nx.push_back({w, l});
                }
                ands = nx;
                for (size_t t = 0; t < ands.size(); t++) {
                    if (ands[t].first != andValues[j]) continue;
                    int lo = ands[t].second, hi = t == 0 ? e : ands[t - 1].second - 1;   // all l with that AND
                    int best = rmq(lo, hi);
                    if (best < INF) cur[e + 1] = best + nums[e];   // value of a subarray = its last element
                    break;
                }
            }
            prev = cur;
        }
        return prev[n] >= INF ? -1 : prev[n];
    }
};
// ---- tests ----
int brute(const vector<int>& a, const vector<int>& av) {
    int n = a.size(), m = av.size(); const int INF = 1e9;
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, INF)); dp[0][0] = 0;
    for (int j = 1; j <= m; j++) for (int e = 1; e <= n; e++) { int v = -1; for (int l = e - 1; l >= 0; l--) { v &= a[l]; if (v == av[j - 1] && dp[j - 1][l] < INF) dp[j][e] = min(dp[j][e], dp[j - 1][l] + a[e - 1]); } }
    return dp[m][n] >= INF ? -1 : dp[m][n];
}
int main() {
    bool ok = true;
    { vector<int> a{1,4,3,3,2}, v{0,3,3,2}; if (Solution().minimumValueSum(a, v) != 12) ok = false; }
    { vector<int> a{2,3,5,7,7,7,5}, v{0,7,5}; if (Solution().minimumValueSum(a, v) != 17) ok = false; }
    { vector<int> a{1,2,3,4}, v{2}; if (Solution().minimumValueSum(a, v) != -1) ok = false; }
    mt19937 rng(101);
    int found = 0;
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10, m = 1 + rng() % min(n, 4);
        vector<int> a(n), v(m); for (auto &x : a) x = 1 + rng() % 8; for (auto &x : v) x = rng() % 8;
        if (rng() % 2) {                          // build a solvable instance from a random split
            vector<int> cuts; for (int i = 1; i < n; i++) cuts.push_back(i); shuffle(cuts.begin(), cuts.end(), rng);
            cuts.resize(m - 1); sort(cuts.begin(), cuts.end()); cuts.insert(cuts.begin(), 0); cuts.push_back(n);
            for (int j = 0; j < m; j++) { int w = -1; for (int i = cuts[j]; i < cuts[j + 1]; i++) w &= a[i]; v[j] = w; }
        }
        int e = brute(a, v), r = Solution().minimumValueSum(a, v);
        found += e != -1;
        if (e != r) { ok = false; cout << "mismatch " << e << " " << r << "\n"; }
    }
    cout << (ok && found > 50 ? "OK 3117" : "FAIL 3117") << "\n";
}
