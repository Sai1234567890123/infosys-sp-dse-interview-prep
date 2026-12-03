// LC 2846 Minimum Edge Weight Equilibrium Queries in a Tree
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> minOperationsQueries(int n, vector<vector<int>>& edges, vector<vector<int>>& queries) {
        vector<vector<pair<int,int>>> adj(n);
        for (auto& e : edges) { adj[e[0]].push_back({e[1], e[2]}); adj[e[1]].push_back({e[0], e[2]}); }
        int LOG = 1; while ((1 << LOG) < n) LOG++;
        vector<vector<int>> up(LOG, vector<int>(n, 0));
        vector<int> depth(n, 0);
        vector<array<int, 27>> cnt(n);               // cnt[v][w] = edges of weight w on path root -> v
        cnt[0].fill(0);
        vector<int> order{0}; vector<bool> seen(n, false); seen[0] = true;
        for (size_t i = 0; i < order.size(); i++) {  // BFS from root 0
            int u = order[i];
            for (auto [v, w] : adj[u]) if (!seen[v]) {
                seen[v] = true; up[0][v] = u; depth[v] = depth[u] + 1;
                cnt[v] = cnt[u]; cnt[v][w]++;
                order.push_back(v);
            }
        }
        for (int k = 1; k < LOG; k++)
            for (int v = 0; v < n; v++) up[k][v] = up[k-1][up[k-1][v]];
        auto lca = [&](int a, int b) {
            if (depth[a] < depth[b]) swap(a, b);
            for (int k = LOG - 1; k >= 0; k--) if (depth[a] - (1 << k) >= depth[b]) a = up[k][a];
            if (a == b) return a;
            for (int k = LOG - 1; k >= 0; k--) if (up[k][a] != up[k][b]) { a = up[k][a]; b = up[k][b]; }
            return up[0][a];
        };
        vector<int> ans;
        for (auto& q : queries) {
            int a = q[0], b = q[1], l = lca(a, b);
            int len = depth[a] + depth[b] - 2 * depth[l], keep = 0;
            for (int w = 1; w <= 26; w++)                // keep the most frequent weight, change the rest
                keep = max(keep, cnt[a][w] + cnt[b][w] - 2 * cnt[l][w]);
            ans.push_back(len - keep);
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(int n, vector<vector<int>>& edges, vector<vector<int>>& queries) {
    vector<vector<pair<int,int>>> adj(n);
    for (auto& e : edges) { adj[e[0]].push_back({e[1], e[2]}); adj[e[1]].push_back({e[0], e[2]}); }
    vector<int> res;
    for (auto& q : queries) {
        vector<int> par(n, -1), pw(n, 0); vector<bool> vis(n, false); queue<int> bq; bq.push(q[0]); vis[q[0]] = true;
        while (!bq.empty()) { int u = bq.front(); bq.pop(); for (auto [v, w] : adj[u]) if (!vis[v]) { vis[v] = true; par[v] = u; pw[v] = w; bq.push(v); } }
        map<int,int> c; int len = 0;
        for (int v = q[1]; v != q[0]; v = par[v]) { c[pw[v]]++; len++; }
        int mx = 0; for (auto& [w, k] : c) mx = max(mx, k);
        res.push_back(len - mx);
    }
    return res;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{0,1,1},{1,2,1},{2,3,1},{3,4,2},{4,5,2},{5,6,2}}, q{{0,3},{3,6},{2,6},{0,6}};
      ok &= Solution().minOperationsQueries(7, e, q) == vector<int>({0,0,1,3}); }
    { vector<vector<int>> e{{1,2,6},{1,3,4},{2,4,6},{2,5,3},{3,6,6},{3,0,8},{7,0,2}}, q{{4,6},{0,4},{6,5},{7,4}};
      ok &= Solution().minOperationsQueries(8, e, q) == vector<int>({1,2,2,3}); }
    if (!ok) { cout << "FAIL 2846 examples\n"; return 0; }
    mt19937 rng(19);
    for (int it = 0; it < 300; it++) {
        int n = 1 + rng() % 12; vector<vector<int>> e, q;
        for (int v = 1; v < n; v++) e.push_back({(int)(rng() % v), v, 1 + (int)(rng() % 3)});
        for (auto& x : e) if (rng() % 2) swap(x[0], x[1]);
        for (int i = 0; i < 10; i++) q.push_back({(int)(rng() % n), (int)(rng() % n)});
        if (Solution().minOperationsQueries(n, e, q) != brute(n, e, q)) { cout << "FAIL 2846 brute\n"; return 0; }
    }
    cout << "OK 2846\n";
}
