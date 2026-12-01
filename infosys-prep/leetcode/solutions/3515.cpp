// LC 3515 Shortest Path in a Weighted Tree
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<long long> bit;
    int N;
    void add(int i, long long v) { for (; i <= N; i += i & -i) bit[i] += v; }
    long long sum(int i) { long long s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; }
public:
    vector<int> treeQueries(int n, vector<vector<int>>& edges, vector<vector<int>>& queries) {
        vector<vector<pair<int, int>>> g(n + 1);
        for (auto& e : edges) { g[e[0]].push_back({e[1], e[2]}); g[e[1]].push_back({e[0], e[2]}); }
        // Euler tour: subtree of v = positions [tin[v], tout[v]]
        vector<int> tin(n + 1), tout(n + 1), par(n + 1, 0), wUp(n + 1, 0);
        N = n; bit.assign(n + 2, 0);
        int timer = 0;
        vector<pair<int, int>> st = {{1, 0}};   // iterative DFS: (node, next child index)
        tin[1] = ++timer;
        while (!st.empty()) {
            auto& [u, idx] = st.back();
            if (idx < (int)g[u].size()) {
                auto [v, w] = g[u][idx++];
                if (v == par[u]) continue;
                par[v] = u; wUp[v] = w; tin[v] = ++timer;
                st.push_back({v, 0});
            } else { tout[u] = timer; st.pop_back(); }
        }
        // dist(x) = sum of edge weights above x; an edge (par v, v) adds its weight to all of v's subtree
        for (int v = 2; v <= n; v++) { add(tin[v], wUp[v]); add(tout[v] + 1, -wUp[v]); }
        vector<int> res;
        for (auto& q : queries) {
            if (q[0] == 1) {
                int v = (par[q[2]] == q[1]) ? q[2] : q[1];   // the child endpoint of the edge
                long long d = q[3] - wUp[v];
                wUp[v] = q[3];
                add(tin[v], d); add(tout[v] + 1, -d);        // range add on v's subtree
            } else res.push_back((int)sum(tin[q[1]]));      // point query
        }
        return res;
    }
};
// ---- tests ----
vector<int> brute(int n, vector<vector<int>> edges, vector<vector<int>>& qs) {
    vector<int> res;
    for (auto& q : qs) {
        if (q[0] == 1) { for (auto& e : edges) if ((e[0] == q[1] && e[1] == q[2]) || (e[0] == q[2] && e[1] == q[1])) e[2] = q[3]; continue; }
        vector<vector<pair<int, int>>> g(n + 1);
        for (auto& e : edges) { g[e[0]].push_back({e[1], e[2]}); g[e[1]].push_back({e[0], e[2]}); }
        vector<long long> d(n + 1, -1); d[1] = 0; vector<int> s = {1};
        while (!s.empty()) { int u = s.back(); s.pop_back(); for (auto [v, w] : g[u]) if (d[v] < 0) { d[v] = d[u] + w; s.push_back(v); } }
        res.push_back(d[q[1]]);
    }
    return res;
}
int main() {
    bool ok = true;
    auto chk = [&](int n, vector<vector<int>> e, vector<vector<int>> q, vector<int> exp, int id) {
        if (Solution().treeQueries(n, e, q) != exp) { ok = false; cout << "FAIL 3515 ex" << id << "\n"; }
    };
    chk(2, {{1,2,7}}, {{2,2},{1,1,2,4},{2,2}}, {7,4}, 1);
    chk(3, {{1,2,2},{1,3,4}}, {{2,1},{2,3},{1,1,3,7},{2,2},{2,3}}, {0,4,2,7}, 2);
    chk(4, {{1,2,2},{2,3,1},{3,4,5}}, {{2,4},{2,3},{1,2,3,3},{2,2},{2,3}}, {8,3,2,5}, 3);
    mt19937 rng(22);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 8 + 1; vector<vector<int>> e;
        for (int v = 2; v <= n; v++) { int p = rng() % (v - 1) + 1; if (rng() % 2) e.push_back({p, v, (int)(rng() % 10 + 1)}); else e.push_back({v, p, (int)(rng() % 10 + 1)}); }
        vector<vector<int>> qs;
        for (int i = 0; i < 15; i++) {
            if (n > 1 && rng() % 2) { auto& ed = e[rng() % e.size()]; if (rng() % 2) qs.push_back({1, ed[0], ed[1], (int)(rng() % 10 + 1)}); else qs.push_back({1, ed[1], ed[0], (int)(rng() % 10 + 1)}); }
            else qs.push_back({2, (int)(rng() % n + 1)});
        }
        if (brute(n, e, qs) != Solution().treeQueries(n, e, qs)) { ok = false; cout << "FAIL 3515 brute\n"; }
    }
    if (ok) cout << "OK 3515\n";
}
