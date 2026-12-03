// LC 2920 Maximum Points After Collecting Coins From All Nodes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumPoints(vector<vector<int>>& edges, vector<int>& coins, int k) {
        int n = coins.size();
        const int T = 15;                         // after 14 halvings every coin count (<= 10^4) is 0
        vector<vector<int>> adj(n);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        // iterative DFS order (the tree can be a long chain)
        vector<int> order, parent(n, -1); order.reserve(n);
        vector<int> st{0}; parent[0] = 0;
        while (!st.empty()) {
            int u = st.back(); st.pop_back(); order.push_back(u);
            for (int v : adj[u]) if (v != parent[u]) { parent[v] = u; st.push_back(v); }
        }
        // dp[u][t] = best points in u's subtree when ancestors used the halving way t times
        vector<array<long long, T>> dp(n);
        for (int idx = n - 1; idx >= 0; idx--) {        // children before parents
            int u = order[idx];
            for (int t = 0; t < T; t++) {
                long long a = (coins[u] >> t) - k;       // way 1: take coins - k
                long long b = coins[u] >> (t + 1);       // way 2: take half, halves the whole subtree
                int t2 = min(t + 1, T - 1);
                for (int v : adj[u]) if (v != parent[u]) {   // children (parent[0] = 0 is never a neighbour)
                    a += dp[v][t]; b += dp[v][t2];
                }
                dp[u][t] = max(a, b);
            }
        }
        return (int)dp[0][0];
    }
};
// ---- tests ----
int brute(vector<vector<int>>& edges, vector<int>& coins, int k) {   // try both ways at every node
    int n = coins.size(); vector<vector<int>> adj(n); for (auto &e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
    vector<int> depthOrder, par(n, -1); vector<int> st{0}; par[0] = 0;
    while (!st.empty()) { int u = st.back(); st.pop_back(); depthOrder.push_back(u); for (int v : adj[u]) if (par[v] == -1 && v != 0) { par[v] = u; st.push_back(v); } }
    int best = INT_MIN;
    for (int m = 0; m < (1 << n); m++) {
        vector<int> halv(n, 0); int pts = 0;
        for (int u : depthOrder) {
            int h = (u == 0) ? 0 : halv[par[u]];
            int c = coins[u] >> min(h, 20);
            if (m >> u & 1) { pts += c / 2; halv[u] = h + 1; } else { pts += c - k; halv[u] = h; }
        }
        best = max(best, pts);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{0,1},{1,2},{2,3}}; vector<int> c{10,10,3,3}; ok &= Solution().maximumPoints(e, c, 5) == 11; }
    { vector<vector<int>> e{{0,1},{0,2}}; vector<int> c{8,4,4}; ok &= Solution().maximumPoints(e, c, 0) == 16; }
    if (!ok) { cout << "FAIL 2920 examples\n"; return 0; }
    mt19937 rng(89);
    for (int it = 0; it < 400; it++) {
        int n = 2 + rng() % 10; vector<int> perm(n); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin() + 1, perm.end(), rng);
        vector<vector<int>> e; for (int i = 1; i < n; i++) e.push_back({perm[i], perm[rng() % i]});
        vector<int> c(n); for (auto &x : c) x = rng() % 50; int k = rng() % 12;
        if (Solution().maximumPoints(e, c, k) != brute(e, c, k)) { cout << "FAIL 2920 brute\n"; return 0; }
    }
    cout << "OK 2920\n";
}
