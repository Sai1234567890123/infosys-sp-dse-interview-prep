// LC 2467 Most Profitable Path in a Tree
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int mostProfitablePath(vector<vector<int>>& edges, int bob, vector<int>& amount) {
        int n = amount.size();
        vector<vector<int>> g(n);
        for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
        // BFS from root 0: parent and depth (= Alice's arrival time) of every node
        vector<int> par(n, -1), dep(n, 0), order{0};
        vector<bool> vis(n, false); vis[0] = true;
        for (size_t k = 0; k < order.size(); k++) {
            int u = order[k];
            for (int v : g[u]) if (!vis[v]) { vis[v] = true; par[v] = u; dep[v] = dep[u] + 1; order.push_back(v); }
        }
        // Bob walks up to the root: he reaches the t-th node on his path at time t
        vector<int> bobT(n, INT_MAX);
        for (int u = bob, t = 0; u != -1; u = par[u], t++) bobT[u] = t;
        // income at a node depends on who gets there first
        vector<int> best(n, INT_MIN);
        for (int u : order) {
            int gain = dep[u] < bobT[u] ? amount[u] : dep[u] == bobT[u] ? amount[u] / 2 : 0;
            best[u] = (u == 0 ? 0 : best[par[u]]) + gain;   // total along the root-to-u path
        }
        int ans = INT_MIN;
        for (int u = 0; u < n; u++) {
            bool leaf = u != 0 && g[u].size() == 1;
            if (leaf) ans = max(ans, best[u]);
        }
        return ans;
    }
};
// ---- tests ----
int brute(int n, const vector<vector<int>>& edges, int bob, vector<int> amount) {
    vector<vector<int>> g(n); for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
    // path from any node to root via DFS parents
    vector<int> par(n, -1); function<void(int,int)> dfs = [&](int u, int p) { par[u] = p; for (int v : g[u]) if (v != p) dfs(v, u); }; dfs(0, -1);
    vector<int> bp; for (int u = bob; u != -1; u = par[u]) bp.push_back(u);
    int ans = INT_MIN;
    for (int leaf = 1; leaf < n; leaf++) if (g[leaf].size() == 1) {
        vector<int> ap; for (int u = leaf; u != -1; u = par[u]) ap.push_back(u); reverse(ap.begin(), ap.end());
        vector<int> amt = amount; int inc = 0;
        for (size_t t = 0; t < ap.size(); t++) {   // step-by-step simulation
            int a = ap[t], b = t < bp.size() ? bp[t] : -1;
            if (a == b) inc += amt[a] / 2; else inc += amt[a];
            amt[a] = 0; if (b >= 0) amt[b] = 0;
        }
        ans = max(ans, inc);
    }
    return ans;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{0,1},{1,2},{1,3},{3,4}}; vector<int> a{-2,4,2,-4,6}; ok &= Solution().mostProfitablePath(e, 3, a) == 6; }
    { vector<vector<int>> e{{0,1}}; vector<int> a{-7280,2350}; ok &= Solution().mostProfitablePath(e, 1, a) == -7280; }
    if (!ok) { cout << "FAIL 2467 examples\n"; return 0; }
    mt19937 rng(71);
    for (int it = 0; it < 500; it++) {
        int n = 2 + rng() % 8; vector<vector<int>> e; for (int v = 1; v < n; v++) e.push_back({(int)(rng() % v), v});
        for (auto& x : e) if (rng() % 2) swap(x[0], x[1]);
        vector<int> a(n); for (auto& x : a) x = 2 * ((int)(rng() % 11) - 5);
        int bob = 1 + rng() % (n - 1);
        if (Solution().mostProfitablePath(e, bob, a) != brute(n, e, bob, a)) { ok = false; break; }
    }
    cout << (ok ? "OK 2467" : "FAIL 2467 brute") << "\n";
}
