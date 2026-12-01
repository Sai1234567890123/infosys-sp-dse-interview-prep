// LC 1786 Number of Restricted Paths From First to Last Node
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countRestrictedPaths(int n, vector<vector<int>>& edges) {
        const long long MOD = 1e9 + 7;
        vector<vector<pair<int,int>>> g(n + 1);
        for (auto& e : edges) { g[e[0]].push_back({e[1], e[2]}); g[e[1]].push_back({e[0], e[2]}); }
        // Dijkstra from node n gives distanceToLastNode for every node
        vector<long long> dist(n + 1, LLONG_MAX);
        priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<>> pq;
        dist[n] = 0; pq.push({0, n});
        vector<int> order;                       // nodes in increasing distance (pop order)
        vector<bool> done(n + 1, false);
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (done[u]) continue;
            done[u] = true; order.push_back(u);
            for (auto [v, w] : g[u]) if (d + w < dist[v]) { dist[v] = d + w; pq.push({dist[v], v}); }
        }
        // ways[u] = restricted paths u -> n; only step to neighbours that are strictly closer
        vector<long long> ways(n + 1, 0);
        ways[n] = 1;
        for (int u : order) {
            if (u == n) continue;
            for (auto [v, w] : g[u]) if (dist[v] < dist[u]) ways[u] = (ways[u] + ways[v]) % MOD;
            if (u == 1) break;
        }
        return (int)ways[1];
    }
};
// ---- tests ----
int brute(int n, vector<vector<int>>& edges) {
    vector<vector<long long>> d(n + 1, vector<long long>(n + 1, 1e18));
    vector<vector<int>> adj(n + 1);
    for (int i = 1; i <= n; i++) d[i][i] = 0;
    for (auto& e : edges) { d[e[0]][e[1]] = d[e[1]][e[0]] = e[2]; adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
    for (int k = 1; k <= n; k++) for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    function<int(int)> go = [&](int u) { if (u == n) return 1; int c = 0; for (int v : adj[u]) if (d[v][n] < d[u][n]) c += go(v); return c; };
    return go(1);
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{1,2,3},{1,3,3},{2,3,1},{1,4,2},{5,2,2},{3,5,1},{5,4,10}}; ok &= Solution().countRestrictedPaths(5, e) == 3; }
    { vector<vector<int>> e{{1,3,1},{4,1,2},{7,3,4},{2,5,3},{5,6,1},{6,7,2},{7,5,3},{2,6,4}}; ok &= Solution().countRestrictedPaths(7, e) == 1; }
    if (!ok) cout << "FAIL 1786 examples\n";
    mt19937 rng(1786);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 7; set<pair<int,int>> used; vector<vector<int>> e;
        for (int v = 2; v <= n; v++) { int u = 1 + rng() % (v - 1); used.insert({u, v}); e.push_back({u, v, 1 + (int)(rng() % 5)}); }
        for (int k = 0; k < 6; k++) { int u = 1 + rng() % n, v = 1 + rng() % n; if (u > v) swap(u, v); if (u == v || used.count({u, v})) continue; used.insert({u, v}); e.push_back({u, v, 1 + (int)(rng() % 5)}); }
        if (Solution().countRestrictedPaths(n, e) != brute(n, e)) { ok = false; cout << "FAIL 1786 brute\n"; }
    }
    cout << (ok ? "OK 1786" : "FAIL 1786") << "\n";
}
