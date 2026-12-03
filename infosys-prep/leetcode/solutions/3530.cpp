// LC 3530 Maximum Profit from Valid Topological Order in DAG
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> pre(n, 0);                        // pre[v] = bitmask of nodes that must come before v
        for (auto& e : edges) pre[e[1]] |= 1 << e[0];
        // dp[mask] = best profit when the nodes in mask fill positions 1..popcount(mask)
        vector<int> dp(1 << n, -1);
        dp[0] = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            if (dp[mask] < 0) continue;
            int pos = __builtin_popcount(mask) + 1;   // next position to fill
            for (int v = 0; v < n; v++)
                if (!(mask >> v & 1) && (pre[v] & mask) == pre[v]) {   // all parents already placed
                    int nm = mask | 1 << v;
                    dp[nm] = max(dp[nm], dp[mask] + score[v] * pos);
                }
        }
        return dp[(1 << n) - 1];
    }
};
// ---- tests ----
int brute(int n, vector<vector<int>>& edges, vector<int>& score) {
    vector<int> p(n); iota(p.begin(), p.end(), 0);
    int best = -1;
    do {
        vector<int> pos(n); for (int i = 0; i < n; i++) pos[p[i]] = i;
        bool ok = true; for (auto& e : edges) if (pos[e[0]] > pos[e[1]]) ok = false;
        if (!ok) continue;
        int s = 0; for (int i = 0; i < n; i++) s += score[p[i]] * (i + 1);
        best = max(best, s);
    } while (next_permutation(p.begin(), p.end()));
    return best;
}
int main() {
    bool good = true;
    auto check = [&](int n, vector<vector<int>> e, vector<int> s, int exp) {
        int got = Solution().maxProfit(n, e, s);
        if (got != exp) { good = false; printf("FAIL 3530 got %d exp %d\n", got, exp); }
    };
    check(2, {{0,1}}, {2,3}, 8);
    check(3, {{0,1},{0,2}}, {1,6,3}, 25);
    mt19937 rng(48);
    for (int t = 0; t < 300 && good; t++) {
        int n = 1 + rng() % 7;
        vector<int> ord(n); iota(ord.begin(), ord.end(), 0); shuffle(ord.begin(), ord.end(), rng);
        vector<vector<int>> e;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (rng() % 3 == 0) e.push_back({ord[i], ord[j]});
        vector<int> s(n); for (auto& x : s) x = 1 + rng() % 50;
        check(n, e, s, brute(n, e, s));
    }
    // worst-case size runs fast
    { int n = 22; vector<vector<int>> e; vector<int> s(n, 100000); auto t0 = clock(); Solution().maxProfit(n, e, s);
      if (double(clock() - t0) / CLOCKS_PER_SEC > 2.0) { good = false; puts("FAIL 3530 slow"); } }
    if (good) puts("OK 3530");
}
