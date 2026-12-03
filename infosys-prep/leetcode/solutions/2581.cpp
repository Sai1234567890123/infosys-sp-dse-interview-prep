// LC 2581 Count Number of Possible Root Nodes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int rootCount(vector<vector<int>>& edges, vector<vector<int>>& guesses, int k) {
        int n = edges.size() + 1;
        vector<vector<int>> adj(n);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        unordered_set<long long> g;                       // guess "u is parent of v" stored as u*n+v
        for (auto& q : guesses) g.insert((long long)q[0] * n + q[1]);
        auto has = [&](int u, int v) { return g.count((long long)u * n + v) ? 1 : 0; };
        // iterative DFS from node 0: parent array and visiting order (parents before children)
        vector<int> par(n, -1), order;
        vector<int> st{0};
        par[0] = 0;
        while (!st.empty()) {
            int u = st.back(); st.pop_back(); order.push_back(u);
            for (int v : adj[u]) if (par[v] == -1) { par[v] = u; st.push_back(v); }
        }
        vector<int> correct(n, 0);
        for (int v : order) if (v != 0) correct[0] += has(par[v], v);   // correct guesses with root 0
        int ans = 0;
        for (int v : order) {
            if (v != 0) {
                int u = par[v];                           // re-root from u to v: only edge u-v flips
                correct[v] = correct[u] - has(u, v) + has(v, u);
            }
            if (correct[v] >= k) ans++;
        }
        return ans;
    }
};
// ---- tests ----
int brute(int n, vector<vector<int>> edges, vector<vector<int>> guesses, int k) {
    vector<vector<int>> adj(n); for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
    int ans = 0;
    for (int r = 0; r < n; r++) {
        vector<int> par(n, -2); par[r] = -1; queue<int> q; q.push(r);
        while (!q.empty()) { int u = q.front(); q.pop(); for (int v : adj[u]) if (par[v] == -2) { par[v] = u; q.push(v); } }
        int c = 0; for (auto& gs : guesses) if (par[gs[1]] == gs[0]) c++;
        if (c >= k) ans++;
    }
    return ans;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{0,1},{1,2},{1,3},{4,2}}, g{{1,3},{0,1},{1,0},{2,4}}; ok &= Solution().rootCount(e, g, 3) == 3; }
    { vector<vector<int>> e{{0,1},{1,2},{2,3},{3,4}}, g{{1,0},{3,4},{2,1},{3,2}}; ok &= Solution().rootCount(e, g, 1) == 5; }
    mt19937 rng(12);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 9; vector<vector<int>> e; vector<vector<int>> all;
        for (int v = 1; v < n; v++) { int u = rng() % v; e.push_back({u, v}); all.push_back({u, v}); all.push_back({v, u}); }
        shuffle(all.begin(), all.end(), rng);
        int gc = 1 + rng() % all.size(); vector<vector<int>> g(all.begin(), all.begin() + gc);
        int k = rng() % (gc + 1);
        if (Solution().rootCount(e, g, k) != brute(n, e, g, k)) ok = false;
    }
    cout << (ok ? "OK 2581" : "FAIL 2581") << "\n";
}
