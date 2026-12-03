// LC 3593 Minimum Increments to Equalize Leaf Paths
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minIncrease(int n, vector<vector<int>>& edges, vector<int>& cost) {
        vector<vector<int>> g(n);
        for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
        // BFS order from root 0, remembering each node's children
        vector<int> order = {0}, par(n, -1);
        vector<vector<int>> ch(n);
        par[0] = 0;
        for (size_t i = 0; i < order.size(); i++)
            for (int v : g[order[i]]) if (par[v] == -1) {
                par[v] = order[i]; ch[order[i]].push_back(v); order.push_back(v);
            }
        vector<long long> best(n, 0);                  // max path sum from node down to a leaf
        int ans = 0;
        for (int i = n - 1; i >= 0; i--) {             // reverse BFS order = children first
            int u = order[i];
            long long mx = 0;
            for (int v : ch[u]) mx = max(mx, best[v]);
            for (int v : ch[u]) if (best[v] < mx) ans++; // raise that child once to reach mx
            best[u] = cost[u] + mx;
        }
        return ans;
    }
};
// ---- tests ----
// brute: try every set S of raised nodes; feasibility via sets of achievable equal path sums
// (each subtree gives either one exact value or a ray [v, inf))
int brute(int n, vector<vector<int>>& edges, vector<int>& cost) {
    vector<vector<int>> ch(n); vector<vector<int>> g(n);
    for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
    vector<int> par(n, -1), order = {0}; par[0] = 0;
    for (size_t i = 0; i < order.size(); i++) for (int v : g[order[i]]) if (par[v] == -1) { par[v] = order[i]; ch[order[i]].push_back(v); order.push_back(v); }
    int best = n;
    for (int S = 0; S < (1 << n); S++) {
        int sz = __builtin_popcount(S); if (sz >= best) continue;
        vector<long long> val(n); vector<int> ray(n); bool feas = true;
        for (int i = n - 1; i >= 0 && feas; i--) {
            int u = order[i]; long long single = -1, lo = 0; bool hasSingle = false;
            for (int v : ch[u]) {
                if (ray[v]) lo = max(lo, val[v]);
                else { if (hasSingle && single != val[v]) feas = false; hasSingle = true; single = val[v]; }
            }
            if (!feas) break;
            long long x; int r;
            if (hasSingle) { if (single < lo) { feas = false; break; } x = single; r = 0; }
            else { x = lo; r = ch[u].empty() ? 0 : 1; }
            val[u] = x + cost[u]; ray[u] = r || (S >> u & 1);
        }
        if (feas) best = sz;
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](int n, vector<vector<int>> e, vector<int> c, int x) { if (Solution().minIncrease(n, e, c) != x) ok = false, cout << "FAIL 3593 ex\n"; };
    chk(3, {{0,1},{0,2}}, {2,1,3}, 1); chk(3, {{0,1},{1,2}}, {5,1,4}, 0); chk(5, {{0,4},{0,1},{1,2},{1,3}}, {3,4,1,1,7}, 1);
    mt19937 rng(26);
    for (int t = 0; t < 300; t++) {
        int n = rng()%9+2; vector<vector<int>> e; vector<int> c(n);
        for (int i = 1; i < n; i++) e.push_back({(int)(rng()%i), i});
        for (auto& x : c) x = rng()%4+1;
        if (Solution().minIncrease(n, e, c) != brute(n, e, c)) { ok = false; cout << "FAIL 3593 brute\n"; break; }
    }
    if (ok) cout << "OK 3593\n";
}
