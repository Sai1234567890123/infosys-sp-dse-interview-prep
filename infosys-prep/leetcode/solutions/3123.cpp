// LC 3123 Find Edges in Shortest Paths
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<long long> dijkstra(int n, vector<vector<pair<int,int>>>& g, int src) {
        vector<long long> d(n, LLONG_MAX);
        priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<>> pq;
        d[src] = 0; pq.push({0, src});
        while (!pq.empty()) {
            auto [du, u] = pq.top(); pq.pop();
            if (du > d[u]) continue;                 // stale entry
            for (auto [v, w] : g[u])
                if (du + w < d[v]) { d[v] = du + w; pq.push({d[v], v}); }
        }
        return d;
    }
public:
    vector<bool> findAnswer(int n, vector<vector<int>>& edges) {
        vector<vector<pair<int,int>>> g(n);
        for (auto& e : edges) { g[e[0]].push_back({e[1], e[2]}); g[e[1]].push_back({e[0], e[2]}); }
        vector<long long> ds = dijkstra(n, g, 0), dt = dijkstra(n, g, n - 1);
        long long D = ds[n - 1];
        vector<bool> ans(edges.size(), false);
        if (D == LLONG_MAX) return ans;              // n-1 unreachable: no shortest path at all
        for (size_t i = 0; i < edges.size(); i++) {
            int a = edges[i][0], b = edges[i][1], w = edges[i][2];
            // edge lies on a shortest path iff dist(0,a) + w + dist(b,n-1) == D (either direction)
            if (ds[a] != LLONG_MAX && dt[b] != LLONG_MAX && ds[a] + w + dt[b] == D) ans[i] = true;
            if (ds[b] != LLONG_MAX && dt[a] != LLONG_MAX && ds[b] + w + dt[a] == D) ans[i] = true;
        }
        return ans;
    }
};
// ---- tests ----
vector<bool> brute(int n, const vector<vector<int>>& e) {
    int m = e.size(); long long best = LLONG_MAX; vector<bool> ans(m, false);
    vector<bool> vis(n, false); vector<int> path;
    vector<pair<long long, vector<int>>> all;
    function<void(int,long long)> dfs = [&](int u, long long d) {
        if (u == n - 1) { all.push_back({d, path}); return; }
        for (int i = 0; i < m; i++) {
            int v = -1; if (e[i][0] == u) v = e[i][1]; else if (e[i][1] == u) v = e[i][0];
            if (v < 0 || vis[v]) continue;
            vis[v] = true; path.push_back(i); dfs(v, d + e[i][2]); path.pop_back(); vis[v] = false;
        }
    };
    vis[0] = true; dfs(0, 0);
    for (auto &p : all) best = min(best, p.first);
    for (auto &p : all) if (p.first == best) for (int i : p.second) ans[i] = true;
    return ans;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{0,1,4},{0,2,1},{1,3,2},{1,4,3},{1,5,1},{2,3,1},{3,5,3},{4,5,2}}; ok &= Solution().findAnswer(6, e) == vector<bool>{true,true,true,false,true,true,true,false}; }
    { vector<vector<int>> e{{2,0,1},{0,1,1},{0,3,4},{3,2,2}}; ok &= Solution().findAnswer(4, e) == vector<bool>{true,false,false,true}; }
    mt19937 rng(19);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 5; vector<vector<int>> e;
        for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) if (rng() % 2) { if (rng() % 2) e.push_back({a, b, 1 + (int)(rng() % 4)}); else e.push_back({b, a, 1 + (int)(rng() % 4)}); }
        if (e.empty()) continue;
        if (Solution().findAnswer(n, e) != brute(n, e)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3123" : "FAIL 3123") << "\n";
}
