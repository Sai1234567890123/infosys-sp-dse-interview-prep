// LC 685 Redundant Connection II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par;
    int find(int x) { return par[x] == x ? x : par[x] = find(par[x]); }
public:
    vector<int> findRedundantDirectedConnection(vector<vector<int>>& edges) {
        int n = edges.size();
        // 1) look for a node with two parents: the two incoming edges are the candidates
        vector<int> parentOf(n + 1, 0);
        int cand1 = -1, cand2 = -1;   // indices of the earlier / later incoming edge
        for (int i = 0; i < n; i++) {
            int v = edges[i][1];
            if (parentOf[v]) { cand1 = parentOf[v] - 1; cand2 = i; }
            else parentOf[v] = i + 1;
        }
        // 2) union-find over all edges except cand2, looking for a cycle
        par.resize(n + 1); iota(par.begin(), par.end(), 0);
        for (int i = 0; i < n; i++) {
            if (i == cand2) continue;
            int a = find(edges[i][0]), b = find(edges[i][1]);
            if (a == b) {   // cycle found
                // with a double parent, the cycle must go through cand1 -> remove it; otherwise this edge
                return cand1 != -1 ? edges[cand1] : edges[i];
            }
            par[b] = a;
        }
        return edges[cand2];   // no cycle without cand2, so cand2 is the extra edge
    }
};
// ---- tests ----
bool isRootedTree(int n, const vector<vector<int>>& e, int skip) {
    vector<int> indeg(n + 1, 0); vector<vector<int>> g(n + 1);
    for (int i = 0; i < (int)e.size(); i++) if (i != skip) { indeg[e[i][1]]++; g[e[i][0]].push_back(e[i][1]); }
    int root = -1;
    for (int v = 1; v <= n; v++) { if (indeg[v] == 0) { if (root != -1) return false; root = v; } else if (indeg[v] > 1) return false; }
    if (root == -1) return false;
    vector<bool> vis(n + 1, false); vector<int> stk{root}; vis[root] = true; int cnt = 1;
    while (!stk.empty()) { int u = stk.back(); stk.pop_back(); for (int v : g[u]) if (!vis[v]) { vis[v] = true; cnt++; stk.push_back(v); } }
    return cnt == n;
}
vector<int> brute(const vector<vector<int>>& e) {
    int n = e.size();
    for (int i = n - 1; i >= 0; i--) if (isRootedTree(n, e, i)) return e[i];
    return {};
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{1,2},{1,3},{2,3}}; ok &= Solution().findRedundantDirectedConnection(e) == vector<int>{2,3}; }
    { vector<vector<int>> e{{1,2},{2,3},{3,4},{4,1},{1,5}}; ok &= Solution().findRedundantDirectedConnection(e) == vector<int>{4,1}; }
    if (!ok) { cout << "FAIL 685 examples\n"; return 0; }
    mt19937 rng(73);
    for (int it = 0; it < 500; it++) {
        int n = 3 + rng() % 6; vector<int> lab(n); iota(lab.begin(), lab.end(), 1); shuffle(lab.begin(), lab.end(), rng);
        vector<vector<int>> e; set<pair<int,int>> has;
        for (int v = 1; v < n; v++) { int p = rng() % v; e.push_back({lab[p], lab[v]}); has.insert({lab[p], lab[v]}); }
        while (true) { int u = 1 + rng() % n, v = 1 + rng() % n; if (u != v && !has.count({u, v})) { e.push_back({u, v}); break; } }
        shuffle(e.begin(), e.end(), rng);
        auto e2 = e;
        if (Solution().findRedundantDirectedConnection(e2) != brute(e)) { ok = false; break; }
    }
    cout << (ok ? "OK 685" : "FAIL 685 brute") << "\n";
}
