// LC 3241 Time Taken to Mark All Nodes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> timeTaken(vector<vector<int>>& edges) {
        int n = edges.size() + 1;
        vector<vector<int>> g(n);
        for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
        auto w = [](int v) { return v % 2 ? 1 : 2; };      // time to spread INTO node v
        // iterative DFS order from root 0
        vector<int> order, par(n, -1); order.reserve(n);
        vector<int> st = {0}; par[0] = 0;
        while (!st.empty()) { int v = st.back(); st.pop_back(); order.push_back(v);
            for (int u : g[v]) if (par[u] == -1) { par[u] = v; st.push_back(u); } }
        par[0] = -1;
        // down1/down2: best and second best farthest time into the subtree; via1 = child giving down1
        vector<int> d1(n, 0), d2(n, 0), via(n, -1);
        for (int i = n - 1; i >= 0; i--) {
            int v = order[i];
            for (int u : g[v]) if (u != par[v]) {
                int c = d1[u] + w(u);
                if (c > d1[v]) { d2[v] = d1[v]; d1[v] = c; via[v] = u; }
                else if (c > d2[v]) d2[v] = c;
            }
        }
        // up[v] = farthest time going out of v's subtree through its parent
        vector<int> up(n, 0), ans(n);
        for (int v : order) {
            for (int u : g[v]) if (u != par[v]) {
                int bestOther = max(up[v], via[v] == u ? d2[v] : d1[v]);
                up[u] = bestOther + w(v);                    // step u -> v costs w(v)
            }
            ans[v] = max(d1[v], up[v]);
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(int n, vector<vector<int>>& edges) {   // Dijkstra-free: tree DFS from every node
    vector<vector<int>> g(n); for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
    vector<int> r(n);
    for (int s = 0; s < n; s++) {
        int best = 0;
        function<void(int,int,int)> dfs = [&](int v, int p, int d) { best = max(best, d);
            for (int u : g[v]) if (u != p) dfs(u, v, d + (u % 2 ? 1 : 2)); };
        dfs(s, -1, 0); r[s] = best;
    }
    return r;
}
int main() {
    bool ok = true; Solution s;
    vector<vector<int>> a = {{0,1},{0,2}}, b = {{0,1}}, c = {{2,4},{0,1},{2,3},{0,2}};
    ok &= s.timeTaken(a) == vector<int>({2,4,3}); ok &= s.timeTaken(b) == vector<int>({1,2}); ok &= s.timeTaken(c) == vector<int>({4,6,3,5,5});
    mt19937 rng(11);
    for (int it = 0; it < 400; it++) {
        int n = rng() % 10 + 2; vector<vector<int>> e;
        for (int i = 1; i < n; i++) e.push_back({(int)(rng() % i), i});
        if (s.timeTaken(e) != brute(n, e)) ok = false;
    }
    cout << (ok ? "OK 3241" : "FAIL 3241") << endl;
}
