// LC 1192 Critical Connections in a Network
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> criticalConnections(int n, vector<vector<int>>& connections) {
        vector<vector<int>> g(n), res;
        for (auto& e : connections) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
        // Tarjan's bridge finding with an explicit stack (a 1e5-long chain would overflow recursion)
        vector<int> tin(n, -1), low(n, 0), par(n, -1), nxt(n, 0);
        int timer = 0;
        vector<int> st{0}; tin[0] = low[0] = timer++;
        while (!st.empty()) {
            int u = st.back();
            if (nxt[u] < (int)g[u].size()) {          // still have neighbours of u to look at
                int v = g[u][nxt[u]++];
                if (v == par[u]) continue;            // don't use the tree edge back to the parent
                if (tin[v] != -1) low[u] = min(low[u], tin[v]);   // back edge to an earlier vertex
                else { par[v] = u; tin[v] = low[v] = timer++; st.push_back(v); }   // tree edge: go deeper
            } else {                                  // u finished: report to its parent
                st.pop_back();
                int p = par[u];
                if (p != -1) {
                    low[p] = min(low[p], low[u]);
                    if (low[u] > tin[p]) res.push_back({p, u});   // u's subtree can't reach p or above: bridge
                }
            }
        }
        return res;
    }
};
// ---- tests ----
set<pair<int,int>> norm(const vector<vector<int>>& v) { set<pair<int,int>> s; for (auto& e : v) s.insert({min(e[0], e[1]), max(e[0], e[1])}); return s; }
bool connectedWithout(int n, vector<vector<int>>& e, int skip) {
    vector<int> p(n); iota(p.begin(), p.end(), 0);
    function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
    int comps = n; for (int i = 0; i < (int)e.size(); i++) if (i != skip) { int a = f(e[i][0]), b = f(e[i][1]); if (a != b) { p[a] = b; comps--; } }
    return comps == 1;
}
int main() {
    bool ok = true;
    { vector<vector<int>> c{{0,1},{1,2},{2,0},{1,3}}; ok &= norm(Solution().criticalConnections(4, c)) == norm({{1,3}}); }
    { vector<vector<int>> c{{0,1}}; ok &= norm(Solution().criticalConnections(2, c)) == norm({{0,1}}); }
    mt19937 rng(71);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 8; vector<vector<int>> e; set<pair<int,int>> s;
        for (int v = 1; v < n; v++) { int u = rng() % v; e.push_back({u, v}); s.insert({u, v}); }
        int extra = rng() % 5;
        for (int t = 0; t < extra; t++) { int a = rng() % n, b = rng() % n; if (a > b) swap(a, b); if (a != b && s.insert({a, b}).second) e.push_back({a, b}); }
        vector<vector<int>> exp; for (int i = 0; i < (int)e.size(); i++) if (!connectedWithout(n, e, i)) exp.push_back(e[i]);
        if (norm(Solution().criticalConnections(n, e)) != norm(exp)) ok = false;
    }
    { int n = 100000; vector<vector<int>> e; for (int v = 1; v < n; v++) e.push_back({v - 1, v});
      ok &= Solution().criticalConnections(n, e).size() == 99999u; }
    cout << (ok ? "OK 1192" : "FAIL 1192") << "\n";
}
