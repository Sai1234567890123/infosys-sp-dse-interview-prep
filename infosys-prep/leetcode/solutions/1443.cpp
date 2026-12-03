// LC 1443 Minimum Time to Collect All Apples in a Tree
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minTime(int n, vector<vector<int>>& edges, vector<bool>& hasApple) {
        vector<vector<int>> g(n);
        for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
        vector<int> par(n, -1), order; order.reserve(n);
        vector<bool> vis(n, false);
        vector<int> st{0}; vis[0] = true;
        while (!st.empty()) {                      // iterative DFS: record a parent-before-child order
            int u = st.back(); st.pop_back(); order.push_back(u);
            for (int v : g[u]) if (!vis[v]) { vis[v] = true; par[v] = u; st.push_back(v); }
        }
        vector<bool> need(hasApple.begin(), hasApple.end());   // need[v]: subtree of v has an apple
        int ans = 0;
        for (int i = n - 1; i > 0; i--) {          // children before parents
            int v = order[i];
            if (need[v]) { ans += 2; need[par[v]] = true; }   // edge to parent walked down and back
        }
        return ans;
    }
};
// ---- tests ----
int brute(int n, vector<vector<int>>& edges, vector<bool>& apple) {   // union of root->apple paths
    vector<vector<int>> g(n); for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
    vector<int> par(n, -1); vector<bool> vis(n, false); queue<int> q; q.push(0); vis[0] = true;
    while (!q.empty()) { int u = q.front(); q.pop(); for (int v : g[u]) if (!vis[v]) { vis[v] = true; par[v] = u; q.push(v); } }
    set<int> used;
    for (int v = 0; v < n; v++) if (apple[v]) for (int x = v; x != 0; x = par[x]) used.insert(x);
    return 2 * used.size();
}
int main() {
    bool ok = true;
    vector<vector<int>> e{{0,1},{0,2},{1,4},{1,5},{2,3},{2,6}};
    { vector<bool> h{false,false,true,false,true,true,false}; ok &= Solution().minTime(7, e, h) == 8; }
    { vector<bool> h{false,false,true,false,false,true,false}; ok &= Solution().minTime(7, e, h) == 6; }
    { vector<bool> h(7, false); ok &= Solution().minTime(7, e, h) == 0; }
    mt19937 rng(19);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<vector<int>> ed;
        for (int v = 1; v < n; v++) { int u = rng() % v; ed.push_back({u, v}); }
        vector<bool> h(n); for (int i = 0; i < n; i++) h[i] = rng() % 3 == 0;
        if (Solution().minTime(n, ed, h) != brute(n, ed, h)) ok = false;
    }
    cout << (ok ? "OK 1443" : "FAIL 1443") << "\n";
}
