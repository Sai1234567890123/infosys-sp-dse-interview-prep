// LC 3419 Minimize the Maximum Edge Weight of Graph
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minMaxWeight(int n, vector<vector<int>>& edges, int threshold) {
        // threshold >= 1 never binds: a tree pointing into 0 needs only one outgoing edge per node.
        // So: smallest W such that every node reaches 0 using edges of weight <= W.
        vector<vector<pair<int, int>>> radj(n);          // reversed graph: walk out of node 0
        for (auto& e : edges) radj[e[1]].push_back({e[0], e[2]});
        // minimax Dijkstra: best[v] = smallest possible max edge on a path v -> 0
        vector<int> best(n, INT_MAX);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
        best[0] = 0;
        pq.push({0, 0});
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d > best[u]) continue;
            for (auto [v, w] : radj[u]) {
                int nd = max(d, w);                      // path cost = its heaviest edge
                if (nd < best[v]) { best[v] = nd; pq.push({nd, v}); }
            }
        }
        int ans = *max_element(best.begin(), best.end());
        return ans == INT_MAX ? -1 : ans;
    }
};
// ---- tests ----
int brute(int n, vector<vector<int>> edges, int th) {
    int E = edges.size(), best = INT_MAX;
    for (int mask = 0; mask < (1 << E); mask++) {
        vector<int> outd(n, 0); int mx = 0; vector<vector<int>> radj(n);
        for (int i = 0; i < E; i++) if (mask >> i & 1) { outd[edges[i][0]]++; mx = max(mx, edges[i][2]); radj[edges[i][1]].push_back(edges[i][0]); }
        bool good = true; for (int v = 0; v < n; v++) if (outd[v] > th) good = false;
        if (!good) continue;
        vector<int> vis(n, 0); vis[0] = 1; queue<int> q; q.push(0);
        while (!q.empty()) { int u = q.front(); q.pop(); for (int v : radj[u]) if (!vis[v]) { vis[v] = 1; q.push(v); } }
        if (count(vis.begin(), vis.end(), 1) == n) best = min(best, mx);
    }
    return best == INT_MAX ? -1 : best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{1,0,1},{2,0,2},{3,0,1},{4,3,1},{2,1,1}}; ok &= Solution().minMaxWeight(5, e, 2) == 1; }
    { vector<vector<int>> e{{0,1,1},{0,2,2},{0,3,1},{0,4,1},{1,2,1},{1,4,1}}; ok &= Solution().minMaxWeight(5, e, 1) == -1; }
    { vector<vector<int>> e{{1,2,1},{1,3,3},{1,4,5},{2,3,2},{3,4,2},{4,0,1}}; ok &= Solution().minMaxWeight(5, e, 1) == 2; }
    { vector<vector<int>> e{{1,2,1},{1,3,3},{1,4,5},{2,3,2},{4,0,1}}; ok &= Solution().minMaxWeight(5, e, 1) == -1; }
    mt19937 rng(23);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 4; int E = 1 + rng() % 9; vector<vector<int>> e; set<array<int,3>> s;
        for (int i = 0; i < E; i++) { int a = rng() % n, b = rng() % n; if (a == b) continue; int w = 1 + rng() % 6; if (s.insert({a, b, w}).second) e.push_back({a, b, w}); }
        if (e.empty()) continue;
        int th = 1 + rng() % (n - 1);
        if (Solution().minMaxWeight(n, e, th) != brute(n, e, th)) ok = false;
    }
    cout << (ok ? "OK 3419" : "FAIL 3419") << "\n";
}
