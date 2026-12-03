// LC 1595 Minimum Cost to Connect Two Groups of Points
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int connectTwoGroups(vector<vector<int>>& cost) {
        int n = cost.size(), m = cost[0].size(), full = 1 << m;
        vector<int> minRight(m, INT_MAX);          // cheapest edge for each right point
        for (int j = 0; j < m; j++)
            for (int i = 0; i < n; i++) minRight[j] = min(minRight[j], cost[i][j]);
        // dp[mask] = min cost after handling some left points, with right points in mask already covered
        const int INF = 1e9;
        vector<int> dp(full, INF), nd(full);
        dp[0] = 0;
        for (int i = 0; i < n; i++) {
            fill(nd.begin(), nd.end(), INF);
            for (int mask = 0; mask < full; mask++) {
                if (dp[mask] == INF) continue;
                for (int j = 0; j < m; j++)        // left point i uses exactly one "main" edge here
                    nd[mask | 1 << j] = min(nd[mask | 1 << j], dp[mask] + cost[i][j]);
            }
            swap(dp, nd);
        }
        int ans = INF;
        for (int mask = 0; mask < full; mask++) {
            if (dp[mask] == INF) continue;
            int extra = 0;                         // uncovered right points take their cheapest edge
            for (int j = 0; j < m; j++) if (!(mask >> j & 1)) extra += minRight[j];
            ans = min(ans, dp[mask] + extra);
        }
        return ans;
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& c) {
    int n = c.size(), m = c[0].size(), E = n * m, best = INT_MAX;
    for (int s = 0; s < (1 << E); s++) {
        vector<int> L(n, 0), R(m, 0); int sum = 0;
        for (int e = 0; e < E; e++) if (s >> e & 1) { L[e / m] = 1; R[e % m] = 1; sum += c[e / m][e % m]; }
        if (count(L.begin(), L.end(), 0) == 0 && count(R.begin(), R.end(), 0) == 0) best = min(best, sum);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> c{{15,96},{36,2}}; if (Solution().connectTwoGroups(c) != 17) ok = false; }
    { vector<vector<int>> c{{1,3,5},{4,1,1},{1,5,3}}; if (Solution().connectTwoGroups(c) != 4) ok = false; }
    { vector<vector<int>> c{{2,5,1},{3,4,7},{8,1,2},{6,2,4},{3,8,8}}; if (Solution().connectTwoGroups(c) != 10) ok = false; }
    mt19937 rng(67);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 3, n = m + rng() % (4 - m + 1);   // n >= m, n*m <= 12
        if (n * m > 12) n = m;
        vector<vector<int>> c(n, vector<int>(m)); for (auto &r : c) for (auto &x : r) x = rng() % 20;
        if (brute(c) != Solution().connectTwoGroups(c)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1595" : "FAIL 1595") << "\n";
}
