// LC 2973 Find Number of Coins to Place in Tree Nodes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<long long> placedCoins(vector<vector<int>>& edges, vector<int>& cost) {
        int n = cost.size();
        vector<vector<int>> g(n);
        for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
        vector<int> order = {0}, par(n, -1);
        par[0] = n;
        for (size_t i = 0; i < order.size(); i++)
            for (int v : g[order[i]]) if (par[v] == -1) { par[v] = order[i]; order.push_back(v); }
        // The best product of 3 is either (3 largest) or (largest * 2 most negative),
        // so each subtree only needs its 3 largest and 2 smallest costs (at most 5 numbers).
        vector<vector<int>> keep(n);                  // candidate costs of each subtree
        vector<long long> coin(n);
        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];
            vector<int>& c = keep[u];
            c.push_back(cost[u]);                     // children have already pushed theirs
            sort(c.begin(), c.end());
            int sz = c.size();
            if (sz > 5) {                             // keep 2 smallest + 3 largest
                c = {c[0], c[1], c[sz - 3], c[sz - 2], c[sz - 1]};
                sz = 5;
            }
            if (sz < 3) coin[u] = 1;                  // only possible when the subtree has < 3 nodes
            else {
                long long best = max((long long)c[sz - 1] * c[sz - 2] * c[sz - 3],
                                     (long long)c[sz - 1] * c[0] * c[1]);
                coin[u] = max(0LL, best);
            }
            if (u != 0) for (int x : c) keep[par[u]].push_back(x);
        }
        return coin;
    }
};
// ---- tests ----
vector<long long> brute(vector<vector<int>>& edges, vector<int>& cost) {
    int n = cost.size(); vector<vector<int>> g(n);
    for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
    vector<long long> res(n);
    function<void(int, int, vector<int>&)> collect = [&](int u, int p, vector<int>& out) { out.push_back(cost[u]); for (int v : g[u]) if (v != p) collect(v, u, out); };
    function<void(int, int)> dfs = [&](int u, int p) {
        vector<int> s; collect(u, p, s);
        if (s.size() < 3) res[u] = 1;
        else { long long b = LLONG_MIN; for (size_t i = 0; i < s.size(); i++) for (size_t j = i + 1; j < s.size(); j++) for (size_t k = j + 1; k < s.size(); k++) b = max(b, (long long)s[i] * s[j] * s[k]); res[u] = max(0LL, b); }
        for (int v : g[u]) if (v != p) dfs(v, u);
    };
    dfs(0, -1);
    return res;
}
int main() {
    bool ok = true;
    vector<vector<vector<int>>> E = {{{0,1},{0,2},{0,3},{0,4},{0,5}}, {{0,1},{0,2},{1,3},{1,4},{1,5},{2,6},{2,7},{2,8}}, {{0,1},{0,2}}};
    vector<vector<int>> C = {{1,2,3,4,5,6},{1,4,2,3,5,7,8,-4,2},{1,2,-2}};
    vector<vector<long long>> out = {{120,1,1,1,1,1},{280,140,32,1,1,1,1,1,1},{0,1,1}};
    for (int i = 0; i < 3; i++) if (Solution().placedCoins(E[i], C[i]) != out[i]) { ok = false; cout << "FAIL 2973 ex" << i + 1 << "\n"; }
    mt19937 rng(19);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 12 + 2; vector<vector<int>> e; vector<int> c(n);
        for (int i = 1; i < n; i++) { int q = rng() % i; if (rng() % 2) e.push_back({q, i}); else e.push_back({i, q}); }
        for (auto& x : c) { x = rng() % 20 + 1; if (rng() % 2) x = -x; }
        if (Solution().placedCoins(e, c) != brute(e, c)) { ok = false; cout << "FAIL 2973 brute\n"; }
    }
    if (ok) cout << "OK 2973\n";
}
