// LC 2493 Divide Nodes Into the Maximum Number of Groups
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int magnificentSets(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n + 1);
        for (auto &e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        // BFS from src: number of layers, or -1 if an edge joins two nodes in the same layer (odd cycle)
        vector<int> dist(n + 1);
        auto layers = [&](int src, vector<int>* comp) {
            fill(dist.begin(), dist.end(), -1);
            queue<int> q; q.push(src); dist[src] = 0;
            int far = 0;
            while (!q.empty()) {
                int u = q.front(); q.pop();
                if (comp) comp->push_back(u);
                far = max(far, dist[u]);
                for (int v : adj[u]) {
                    if (dist[v] == -1) { dist[v] = dist[u] + 1; q.push(v); }
                    else if (dist[v] == dist[u]) return -1;   // groups must differ by exactly 1
                }
            }
            return far + 1;
        };
        vector<bool> seen(n + 1, false);
        int total = 0;
        for (int s = 1; s <= n; s++) {
            if (seen[s]) continue;
            vector<int> comp;
            if (layers(s, &comp) == -1) return -1;           // not bipartite: impossible
            int best = 0;
            for (int u : comp) { seen[u] = true; best = max(best, layers(u, nullptr)); }  // try every start node
            total += best;                                   // components are independent: stack their groups
        }
        return total;
    }
};
// ---- tests ----
int brute(int n, vector<vector<int>>& e) {   // try every labelling with labels 1..n, labels used must be exactly 1..m
    int best = -1; vector<int> g(n + 1, 1);
    while (true) {
        bool okk = true;
        for (auto &x : e) if (abs(g[x[0]] - g[x[1]]) != 1) { okk = false; break; }
        if (okk) { int mx = *max_element(g.begin() + 1, g.end()); vector<bool> used(mx + 1, false); for (int i = 1; i <= n; i++) used[g[i]] = true;
            bool all = true; for (int v = 1; v <= mx; v++) if (!used[v]) all = false; if (all) best = max(best, mx); }
        int i = 1; while (i <= n && g[i] == n) { g[i] = 1; i++; } if (i > n) break; g[i]++;
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](int n, vector<vector<int>> e, int exp) { int r = Solution().magnificentSets(n, e); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk(6, {{1,2},{1,4},{1,5},{2,6},{2,3},{4,6}}, 4);
    chk(3, {{1,2},{2,3},{3,1}}, -1);
    mt19937 rng(97);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 6; set<pair<int,int>> s; int m = rng() % (n * 2 + 1);
        for (int t = 0; t < m; t++) { int a = 1 + rng() % n, b = 1 + rng() % n; if (a != b) s.insert({min(a,b), max(a,b)}); }
        if (s.empty() && n >= 2) s.insert({1, 2});
        if (s.empty()) continue;   // edges.length >= 1
        vector<vector<int>> e; for (auto [a, b] : s) e.push_back({a, b});
        chk(n, e, brute(n, e));
    }
    cout << (ok ? "OK 2493" : "FAIL 2493") << "\n";
}
