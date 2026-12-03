// LC 1928 Minimum Cost to Reach Destination in Time
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minCost(int maxTime, vector<vector<int>>& edges, vector<int>& passingFees) {
        int n = passingFees.size();
        const int INF = INT_MAX / 2;
        // dp[t][v] = minimum fee to stand at city v after exactly t minutes
        vector<vector<int>> dp(maxTime + 1, vector<int>(n, INF));
        dp[0][0] = passingFees[0];
        for (int t = 1; t <= maxTime; t++)
            for (auto &e : edges) {
                int u = e[0], v = e[1], w = e[2];
                if (w > t) continue;
                // arrive at v at time t via u (and the reverse direction)
                dp[t][v] = min(dp[t][v], dp[t - w][u] + passingFees[v]);
                dp[t][u] = min(dp[t][u], dp[t - w][v] + passingFees[u]);
            }
        int best = INF;
        for (int t = 0; t <= maxTime; t++) best = min(best, dp[t][n - 1]);
        return best >= INF ? -1 : best;
    }
};
// ---- tests ----
int bestB;
void dfs(int u, int t, int cost, int T, vector<vector<int>> &e, vector<int> &f) {
    int n = f.size();
    if (u == n - 1) bestB = min(bestB, cost);
    for (auto &x : e) for (int d = 0; d < 2; d++) {
        int a = d ? x[1] : x[0], b = d ? x[0] : x[1];
        if (a == u && t + x[2] <= T) dfs(b, t + x[2], cost + f[b], T, e, f);
    }
}
int main() {
    bool ok = true;
    vector<vector<int>> e{{0,1,10},{1,2,10},{2,5,10},{0,3,1},{3,4,10},{4,5,15}}; vector<int> f{5,1,2,20,20,3};
    ok &= Solution().minCost(30, e, f) == 11;
    ok &= Solution().minCost(29, e, f) == 48;
    ok &= Solution().minCost(25, e, f) == -1;
    mt19937 rng(1928);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 4, m = n - 1 + rng() % 3; vector<vector<int>> ed;
        for (int i = 0; i < m; i++) { int a = rng() % n, b = rng() % n; if (a == b) b = (a + 1) % n; ed.push_back({a, b, 2 + (int)(rng() % 3)}); }
        vector<int> fee(n); for (auto &x : fee) x = 1 + rng() % 9;
        int T = 1 + rng() % 10;
        bestB = INT_MAX; dfs(0, 0, fee[0], T, ed, fee); int exp = bestB == INT_MAX ? -1 : bestB;
        if (Solution().minCost(T, ed, fee) != exp) { ok = false; cout << "FAIL 1928 brute\n"; }
    }
    cout << (ok ? "OK 1928" : "FAIL 1928") << "\n";
}
