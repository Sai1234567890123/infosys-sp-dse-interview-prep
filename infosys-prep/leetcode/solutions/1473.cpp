// LC 1473 Paint House III
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minCost(vector<int>& houses, vector<vector<int>>& cost, int m, int n, int target) {
        const int INF = 1e9;
        // dp[c][t] = min cost for houses 0..i with house i colored c (1..n) and t neighborhoods so far
        vector<vector<int>> dp(n + 1, vector<int>(target + 1, INF));
        for (int c = 1; c <= n; c++)
            if (houses[0] == 0 || houses[0] == c) dp[c][1] = houses[0] ? 0 : cost[0][c - 1];
        for (int i = 1; i < m; i++) {
            vector<vector<int>> nd(n + 1, vector<int>(target + 1, INF));
            for (int c = 1; c <= n; c++) {
                if (houses[i] != 0 && houses[i] != c) continue;     // pre-painted: its color is fixed
                int paint = houses[i] ? 0 : cost[i][c - 1];
                for (int t = 1; t <= target; t++) {
                    int best = dp[c][t];                            // same color as before: same neighborhood
                    for (int pc = 1; pc <= n; pc++)                 // different color: starts neighborhood t
                        if (pc != c) best = min(best, dp[pc][t - 1]);
                    if (best < INF) nd[c][t] = best + paint;
                }
            }
            dp = nd;
        }
        int ans = INF;
        for (int c = 1; c <= n; c++) ans = min(ans, dp[c][target]);
        return ans >= INF ? -1 : ans;
    }
};
// ---- tests ----
int brute(const vector<int>& h, const vector<vector<int>>& cost, int m, int n, int target) {
    int best = INT_MAX; vector<int> col(m);
    function<void(int)> go = [&](int i) {
        if (i == m) { int nb = 1, c = 0; for (int k = 1; k < m; k++) nb += col[k] != col[k-1];
            if (nb != target) return;
            for (int k = 0; k < m; k++) if (!h[k]) c += cost[k][col[k]-1];
            best = min(best, c); return; }
        for (int c = 1; c <= n; c++) if (!h[i] || h[i] == c) { col[i] = c; go(i + 1); }
    };
    go(0); return best == INT_MAX ? -1 : best;
}
int main() {
    bool ok = true;
    vector<vector<int>> c1{{1,10},{10,1},{10,1},{1,10},{5,1}};
    { vector<int> h{0,0,0,0,0}; ok &= Solution().minCost(h, c1, 5, 2, 3) == 9; }
    { vector<int> h{0,2,1,2,0}; ok &= Solution().minCost(h, c1, 5, 2, 3) == 11; }
    { vector<int> h{3,1,2,3}; vector<vector<int>> c{{1,1,1},{1,1,1},{1,1,1},{1,1,1}}; ok &= Solution().minCost(h, c, 4, 3, 3) == -1; }
    mt19937 rng(33);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 3, target = 1 + rng() % m;
        vector<int> h(m); for (auto& x : h) x = rng() % 2 ? 0 : (int)(rng() % (n + 1));
        vector<vector<int>> c(m, vector<int>(n)); for (auto& r : c) for (auto& x : r) x = 1 + rng() % 10;
        if (Solution().minCost(h, c, m, n, target) != brute(h, c, m, n, target)) ok = false;
    }
    { vector<int> h(100, 0); vector<vector<int>> c(100, vector<int>(20, 7)); ok &= Solution().minCost(h, c, 100, 20, 50) == 700; }   // max size
    cout << (ok ? "OK 1473" : "FAIL 1473") << "\n";
}
