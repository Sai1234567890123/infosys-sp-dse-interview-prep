// LC 882 Reachable Nodes In Subdivided Graph
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int reachableNodes(vector<vector<int>>& edges, int maxMoves, int n) {
        // an edge with cnt new nodes is a road of length cnt + 1 between original nodes
        vector<vector<pair<int,int>>> g(n);
        for (auto& e : edges) {
            g[e[0]].push_back({e[1], e[2] + 1});
            g[e[1]].push_back({e[0], e[2] + 1});
        }
        vector<long long> dist(n, LLONG_MAX);
        priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<>> pq;
        dist[0] = 0; pq.push({0, 0});
        while (!pq.empty()) {                          // Dijkstra on the original nodes only
            auto [d, u] = pq.top(); pq.pop();
            if (d > dist[u]) continue;
            for (auto [v, w] : g[u])
                if (d + w < dist[v]) { dist[v] = d + w; pq.push({dist[v], v}); }
        }
        long long ans = 0;
        for (int i = 0; i < n; i++) if (dist[i] <= maxMoves) ans++;      // original nodes
        for (auto& e : edges) {
            // moves left at each end walk into the edge from that side; overlap counted once
            long long a = dist[e[0]] <= maxMoves ? maxMoves - dist[e[0]] : 0;
            long long b = dist[e[1]] <= maxMoves ? maxMoves - dist[e[1]] : 0;
            ans += min<long long>(e[2], a + b);
        }
        return (int)ans;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& edges, int maxMoves, int n) {   // build the subdivided graph and BFS
    vector<vector<int>> g(n);
    for (auto& e : edges) {
        int prev = e[0];
        for (int c = 0; c < e[2]; c++) { int id = g.size(); g.push_back({}); g[prev].push_back(id); g[id].push_back(prev); prev = id; }
        g[prev].push_back(e[1]); g[e[1]].push_back(prev);
    }
    vector<int> d(g.size(), -1); d[0] = 0; queue<int> q; q.push(0); int cnt = 0;
    while (!q.empty()) { int u = q.front(); q.pop(); if (d[u] <= maxMoves) cnt++; for (int v : g[u]) if (d[v] < 0) { d[v] = d[u] + 1; q.push(v); } }
    return cnt;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{0,1,10},{0,2,1},{1,2,2}}; ok &= Solution().reachableNodes(e, 6, 3) == 13; }
    { vector<vector<int>> e{{0,1,4},{1,2,6},{0,2,8},{1,3,1}}; ok &= Solution().reachableNodes(e, 10, 4) == 23; }
    { vector<vector<int>> e{{1,2,4},{1,4,5},{1,3,1},{2,3,4},{3,4,5}}; ok &= Solution().reachableNodes(e, 17, 5) == 1; }
    mt19937 rng(43);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6; vector<vector<int>> e;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (rng() % 2) e.push_back({i, j, (int)(rng() % 6)});
        int mm = rng() % 15;
        if (Solution().reachableNodes(e, mm, n) != brute(e, mm, n)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 882" : "FAIL 882") << "\n";
}
