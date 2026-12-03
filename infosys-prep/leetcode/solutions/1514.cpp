// LC 1514 Path with Maximum Probability
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    double maxProbability(int n, vector<vector<int>>& edges, vector<double>& succProb, int start_node, int end_node) {
        vector<vector<pair<int, double>>> adj(n);
        for (size_t i = 0; i < edges.size(); i++) {
            adj[edges[i][0]].push_back({edges[i][1], succProb[i]});
            adj[edges[i][1]].push_back({edges[i][0], succProb[i]});
        }
        // Dijkstra on "best probability": multiplying by p <= 1 never increases a value,
        // so the largest unsettled probability is final when popped (like the smallest distance).
        vector<double> best(n, 0.0);
        priority_queue<pair<double, int>> pq;              // max-heap on probability
        best[start_node] = 1.0; pq.push({1.0, start_node});
        while (!pq.empty()) {
            auto [p, u] = pq.top(); pq.pop();
            if (p < best[u]) continue;                     // stale entry
            if (u == end_node) return p;
            for (auto [v, w] : adj[u])
                if (p * w > best[v]) { best[v] = p * w; pq.push({best[v], v}); }
        }
        return 0.0;                                        // end not reachable
    }
};
// ---- tests ----
double brute(int n, vector<vector<int>>& e, vector<double>& p, int s, int t) {   // Bellman-Ford style relaxation
    vector<double> b(n, 0); b[s] = 1;
    for (int it = 0; it < n; it++) for (size_t i = 0; i < e.size(); i++) {
        int u = e[i][0], v = e[i][1];
        b[v] = max(b[v], b[u] * p[i]); b[u] = max(b[u], b[v] * p[i]);
    }
    return b[t];
}
int main() {
    bool ok = true;
    auto chk = [&](int n, vector<vector<int>> e, vector<double> p, int s, int t, double exp) { double r = Solution().maxProbability(n, e, p, s, t); if (fabs(r - exp) > 1e-5) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk(3, {{0,1},{1,2},{0,2}}, {0.5,0.5,0.2}, 0, 2, 0.25);
    chk(3, {{0,1},{1,2},{0,2}}, {0.5,0.5,0.3}, 0, 2, 0.30);
    chk(3, {{0,1}}, {0.5}, 0, 2, 0.0);
    mt19937 rng(157);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 7; set<pair<int,int>> es; int m = rng() % 12;
        for (int t = 0; t < m; t++) { int a = rng() % n, b = rng() % n; if (a != b) es.insert({min(a,b), max(a,b)}); }
        vector<vector<int>> e; vector<double> p; for (auto [a, b] : es) { e.push_back({a, b}); p.push_back((rng() % 101) / 100.0); }
        int s = rng() % n, t; do t = rng() % n; while (t == s);
        chk(n, e, p, s, t, brute(n, e, p, s, t));
    }
    cout << (ok ? "OK 1514" : "FAIL 1514") << "\n";
}
