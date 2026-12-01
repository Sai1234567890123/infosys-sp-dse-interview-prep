// LC 3249 Count the Number of Good Nodes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countGoodNodes(vector<vector<int>>& edges) {
        int n = edges.size() + 1;
        vector<vector<int>> adj(n);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        // iterative DFS order from root 0, then process in reverse (children before parents)
        vector<int> order, parent(n, -1);
        vector<bool> seen(n, false);
        stack<int> st; st.push(0); seen[0] = true;
        while (!st.empty()) {
            int u = st.top(); st.pop(); order.push_back(u);
            for (int v : adj[u]) if (!seen[v]) { seen[v] = true; parent[v] = u; st.push(v); }
        }
        vector<int> sz(n, 1);
        int good = 0;
        for (int i = n - 1; i >= 0; i--) {
            int u = order[i], childSize = -1;
            bool ok = true;
            for (int v : adj[u]) {
                if (v == parent[u]) continue;
                if (childSize == -1) childSize = sz[v];
                else if (sz[v] != childSize) ok = false;   // children subtrees must all match
                sz[u] += sz[v];
            }
            if (ok) good++;                                // leaves are good too
        }
        return good;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> a = {{0,1},{0,2},{1,3},{1,4},{2,5},{2,6}};
    vector<vector<int>> b = {{0,1},{1,2},{2,3},{3,4},{0,5},{1,6},{2,7},{3,8}};
    vector<vector<int>> c = {{0,1},{1,2},{1,3},{1,4},{0,5},{5,6},{6,7},{7,8},{0,9},{9,10},{9,12},{10,11}};
    ok &= sol.countGoodNodes(a) == 7;
    ok &= sol.countGoodNodes(b) == 6;
    ok &= sol.countGoodNodes(c) == 12;
    mt19937 rng(113);
    for (int t = 0; t < 300 && ok; t++) {      // brute: recursive subtree sizes
        int n = rng() % 10 + 2; vector<vector<int>> e; vector<int> par(n, -1);
        for (int i = 1; i < n; i++) { par[i] = rng() % i; e.push_back({par[i], i}); }
        vector<int> sz(n, 1); for (int i = n - 1; i > 0; i--) sz[par[i]] += sz[i];
        int br = 0;
        for (int u = 0; u < n; u++) { set<int> s; for (int v = 1; v < n; v++) if (par[v] == u) s.insert(sz[v]); br += s.size() <= 1; }
        if (sol.countGoodNodes(e) != br) ok = false;
    }
    puts(ok ? "OK 3249" : "FAIL 3249");
}
