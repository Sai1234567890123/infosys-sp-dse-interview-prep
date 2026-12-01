// LC 2858 Minimum Edge Reversals So Every Node Is Reachable
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> minEdgeReversals(int n, vector<vector<int>>& edges) {
        // store each edge both ways; cost 0 along the original direction, 1 against it
        vector<vector<pair<int,int>>> g(n);
        for (auto& e : edges) {
            g[e[0]].push_back({e[1], 0});
            g[e[1]].push_back({e[0], 1});
        }
        vector<int> ans(n, 0), order, parent(n, -1), pcost(n, 0);
        // 1. iterative DFS from 0: answer for root = number of edges pointing toward it
        vector<int> st = {0};
        parent[0] = 0;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            order.push_back(u);
            for (auto [v, c] : g[u]) if (parent[v] == -1) {
                parent[v] = u; pcost[v] = c; ans[0] += c; st.push_back(v);
            }
        }
        // 2. reroot: moving root u -> child v flips only edge (u,v):
        //    if it pointed u->v (cost 0) it now needs a reversal (+1), else it no longer does (-1)
        for (int u : order) if (u != 0)
            ans[u] = ans[parent[u]] + (pcost[u] == 0 ? 1 : -1);
        return ans;
    }
};
// ---- tests ----
vector<int> brute(int n, vector<vector<int>>& edges) {
    vector<vector<pair<int,int>>> g(n);
    for (auto& e : edges) { g[e[0]].push_back({e[1],0}); g[e[1]].push_back({e[0],1}); }
    vector<int> res(n);
    for (int r = 0; r < n; r++) {
        int c = 0; vector<int> seen(n, 0); vector<int> st = {r}; seen[r] = 1;
        while (!st.empty()) { int u = st.back(); st.pop_back(); for (auto [v, w] : g[u]) if (!seen[v]) { seen[v] = 1; c += w; st.push_back(v); } }
        res[r] = c;
    }
    return res;
}
int main() {
    bool ok = true;
    auto chk = [&](int n, vector<vector<int>> e, vector<int> x) { if (Solution().minEdgeReversals(n, e) != x) ok = false, cout << "FAIL 2858 ex\n"; };
    chk(4, {{2,0},{2,1},{1,3}}, {1,1,0,2}); chk(3, {{1,2},{2,0}}, {2,0,1});
    mt19937 rng(20);
    for (int t = 0; t < 300; t++) {
        int n = rng()%10+2; vector<vector<int>> e;
        for (int i = 1; i < n; i++) { int p = rng()%i; if (rng()%2) e.push_back({p,i}); else e.push_back({i,p}); }
        if (Solution().minEdgeReversals(n, e) != brute(n, e)) { ok = false; cout << "FAIL 2858 brute\n"; break; }
    }
    if (ok) cout << "OK 2858\n";
}
