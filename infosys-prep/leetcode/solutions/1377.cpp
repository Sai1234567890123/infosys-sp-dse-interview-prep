// LC 1377 Frog Position After T Seconds
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    double frogPosition(int n, vector<vector<int>>& edges, int t, int target) {
        vector<vector<int>> g(n + 1);
        for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
        // the path 1 -> target is unique in a tree; walk it with DFS carrying probability
        function<double(int, int, int, double)> dfs = [&](int v, int par, int time, double p) -> double {
            int kids = (int)g[v].size() - (par != 0);   // unvisited neighbours = children
            if (v == target)                            // must be here at time t (or stuck here)
                return (time == t || kids == 0) ? p : 0.0;
            if (time == t || kids == 0) return 0.0;
            for (int u : g[v])
                if (u != par) {
                    double r = dfs(u, v, time + 1, p / kids);
                    if (r > 0) return r;
                }
            return 0.0;
        };
        return dfs(1, 0, 0, 1.0);
    }
};
// ---- tests ----
// brute: push the whole probability distribution forward t seconds
double brute(int n, vector<vector<int>>& edges, int t, int target) {
    vector<vector<int>> g(n + 1);
    for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
    vector<int> par(n + 1, 0); vector<int> order{1}; vector<bool> seen(n + 1); seen[1] = true;
    for (size_t i = 0; i < order.size(); i++) for (int u : g[order[i]]) if (!seen[u]) { seen[u] = true; par[u] = order[i]; order.push_back(u); }
    vector<double> d(n + 1, 0); d[1] = 1;
    for (int s = 0; s < t; s++) {
        vector<double> nd(n + 1, 0);
        for (int v = 1; v <= n; v++) {
            if (d[v] == 0) continue;
            vector<int> ch; for (int u : g[v]) if (u != par[v]) ch.push_back(u);
            if (ch.empty()) nd[v] += d[v]; else for (int u : ch) nd[u] += d[v] / ch.size();
        }
        d = nd;
    }
    return d[target];
}
int main() {
    bool ok = true;
    vector<vector<int>> e = {{1,2},{1,3},{1,7},{2,4},{2,6},{3,5}};
    Solution s;
    if (fabs(s.frogPosition(7, e, 2, 4) - 0.16666666666666666) > 1e-5) { ok = false; cout << "FAIL 1377 ex1\n"; }
    if (fabs(s.frogPosition(7, e, 1, 7) - 0.3333333333333333) > 1e-5) { ok = false; cout << "FAIL 1377 ex2\n"; }
    mt19937 rng(1377);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 10 + 1; vector<vector<int>> ed;
        for (int v = 2; v <= n; v++) ed.push_back({(int)(rng() % (v - 1)) + 1, v});
        int t = rng() % 8 + 1, tg = rng() % n + 1;
        if (fabs(s.frogPosition(n, ed, t, tg) - brute(n, ed, t, tg)) > 1e-9) { ok = false; cout << "FAIL 1377 brute\n"; }
    }
    if (ok) cout << "OK 1377\n";
}
