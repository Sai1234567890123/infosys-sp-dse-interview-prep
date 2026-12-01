// LC 2203 Minimum Weighted Subgraph With the Required Paths
#include <bits/stdc++.h>
using namespace std;
class Solution {
    typedef long long ll;
    vector<ll> dijkstra(int n, vector<vector<pair<int,int>>>& g, int s) {
        vector<ll> d(n, LLONG_MAX);
        priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<>> pq;
        d[s] = 0; pq.push({0, s});
        while (!pq.empty()) {
            auto [du, u] = pq.top(); pq.pop();
            if (du > d[u]) continue;
            for (auto [v, w] : g[u]) if (du + w < d[v]) { d[v] = du + w; pq.push({d[v], v}); }
        }
        return d;
    }
public:
    long long minimumWeight(int n, vector<vector<int>>& edges, int src1, int src2, int dest) {
        vector<vector<pair<int,int>>> g(n), rg(n);
        for (auto& e : edges) { g[e[0]].push_back({e[1], e[2]}); rg[e[1]].push_back({e[0], e[2]}); }
        auto d1 = dijkstra(n, g, src1), d2 = dijkstra(n, g, src2);
        auto d3 = dijkstra(n, rg, dest);              // distances TO dest via reversed edges
        ll best = LLONG_MAX;
        for (int v = 0; v < n; v++)                    // v = meeting point of the two paths
            if (d1[v] != LLONG_MAX && d2[v] != LLONG_MAX && d3[v] != LLONG_MAX)
                best = min(best, d1[v] + d2[v] + d3[v]);
        return best == LLONG_MAX ? -1 : best;
    }
};
// ---- tests ----
long long brute(int n, vector<vector<int>>& e, int s1, int s2, int d) {   // try every edge subset
    int m = e.size(); long long best = -1;
    for (int mask = 0; mask < (1 << m); mask++) {
        vector<vector<int>> g(n); long long w = 0;
        for (int i = 0; i < m; i++) if (mask >> i & 1) { g[e[i][0]].push_back(e[i][1]); w += e[i][2]; }
        auto reach = [&](int s) { vector<int> vis(n); vector<int> st = {s}; vis[s] = 1;
            while (!st.empty()) { int u = st.back(); st.pop_back(); for (int v : g[u]) if (!vis[v]) { vis[v] = 1; st.push_back(v); } }
            return vis[d] == 1; };
        if (reach(s1) && reach(s2) && (best == -1 || w < best)) best = w;
    }
    return best;
}
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> e1 = {{0,2,2},{0,5,6},{1,0,3},{1,4,5},{2,1,1},{2,3,3},{2,3,4},{3,4,2},{4,5,1}};
    vector<vector<int>> e2 = {{0,1,1},{2,1,1}};
    ok &= sol.minimumWeight(6, e1, 0, 1, 5) == 9;
    ok &= sol.minimumWeight(3, e2, 0, 1, 2) == -1;
    mt19937 rng(2203);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 4 + 3, m = rng() % 11; vector<vector<int>> e;
        for (int i = 0; i < m; i++) { int a = rng() % n, b = rng() % n; if (a == b) continue; e.push_back({a, b, (int)(rng() % 9 + 1)}); }
        if (sol.minimumWeight(n, e, 0, 1, 2) != brute(n, e, 0, 1, 2)) { ok = false; }
    }
    puts(ok ? "OK 2203" : "FAIL 2203");
}
