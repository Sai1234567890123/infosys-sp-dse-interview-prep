// LC 2608 Shortest Cycle in a Graph
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findShortestCycle(int n, vector<vector<int>>& edges) {
        vector<vector<int>> g(n);
        for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
        int best = INT_MAX;
        for (int s = 0; s < n; s++) {                  // BFS from every vertex
            vector<int> dist(n, -1), par(n, -1);
            queue<int> q; q.push(s); dist[s] = 0;
            while (!q.empty()) {
                int v = q.front(); q.pop();
                for (int u : g[v]) {
                    if (dist[u] < 0) { dist[u] = dist[v] + 1; par[u] = v; q.push(u); }
                    else if (par[v] != u)              // non-tree edge closes a cycle through (near) s
                        best = min(best, dist[u] + dist[v] + 1);
                }
            }
        }
        return best == INT_MAX ? -1 : best;
    }
};
// ---- tests ----
// brute: for every edge (u,v), remove it and find the shortest u->v path; cycle = path + 1
int brute(int n, vector<vector<int>>& edges) {
    int best = INT_MAX;
    for (size_t k = 0; k < edges.size(); k++) {
        vector<vector<int>> g(n);
        for (size_t j = 0; j < edges.size(); j++) if (j != k) { g[edges[j][0]].push_back(edges[j][1]); g[edges[j][1]].push_back(edges[j][0]); }
        vector<int> d(n, -1); queue<int> q; q.push(edges[k][0]); d[edges[k][0]] = 0;
        while (!q.empty()) { int v = q.front(); q.pop(); for (int u : g[v]) if (d[u] < 0) { d[u] = d[v] + 1; q.push(u); } }
        if (d[edges[k][1]] >= 0) best = min(best, d[edges[k][1]] + 1);
    }
    return best == INT_MAX ? -1 : best;
}
int main() {
    bool ok = true;
    { Solution s; vector<vector<int>> e = {{0,1},{1,2},{2,0},{3,4},{4,5},{5,6},{6,3}}; if (s.findShortestCycle(7, e) != 3) { ok = false; cout << "FAIL 2608 ex1\n"; } }
    { Solution s; vector<vector<int>> e = {{0,1},{0,2}}; if (s.findShortestCycle(4, e) != -1) { ok = false; cout << "FAIL 2608 ex2\n"; } }
    mt19937 rng(2608);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 9 + 2; vector<vector<int>> e; int p = rng() % 4 + 1;
        for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) if (rng() % (p + 2) == 0) e.push_back({a, b});
        if (e.empty()) continue;
        Solution s; if (s.findShortestCycle(n, e) != brute(n, e)) { ok = false; cout << "FAIL 2608 brute\n"; }
    }
    if (ok) cout << "OK 2608\n";
}
