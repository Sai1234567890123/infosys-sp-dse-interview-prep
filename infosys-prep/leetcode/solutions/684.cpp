// LC 684 Redundant Connection
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par;
    int find(int x) { while (par[x] != x) x = par[x] = par[par[x]]; return x; }
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        par.assign(edges.size() + 1, 0); iota(par.begin(), par.end(), 0);
        for (auto &e : edges) {
            int a = find(e[0]), b = find(e[1]);
            if (a == b) return e;   // endpoints already connected: this edge closes the cycle
            par[a] = b;
        }
        return {};
    }
};
// ---- tests ----
bool isTree(int n, vector<vector<int>> &e, int skip) {
    vector<int> p(n + 1); iota(p.begin(), p.end(), 0);
    function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
    for (int i = 0; i < (int)e.size(); i++) if (i != skip) { int a = f(e[i][0]), b = f(e[i][1]); if (a == b) return false; p[a] = b; }
    return true;
}
int main() {
    bool ok = true;
    { Solution s; vector<vector<int>> e{{1,2},{1,3},{2,3}}; if (s.findRedundantConnection(e) != vector<int>{2,3}) ok = false; }
    { Solution s; vector<vector<int>> e{{1,2},{2,3},{3,4},{1,4},{1,5}}; if (s.findRedundantConnection(e) != vector<int>{1,4}) ok = false; }
    mt19937 rng(8);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 8 + 3; set<pair<int,int>> es;
        for (int v = 2; v <= n; v++) { int u = rng() % (v - 1) + 1; es.insert({u, v}); }
        while (true) { int a = rng() % n + 1, b = rng() % n + 1; if (a > b) swap(a, b); if (a != b && !es.count({a, b})) { es.insert({a, b}); break; } }
        vector<vector<int>> e; for (auto &pr : es) e.push_back({pr.first, pr.second}); shuffle(e.begin(), e.end(), rng);
        vector<int> exp; for (int i = n - 1; i >= 0; i--) if (isTree(n, e, i)) { exp = e[i]; break; }
        Solution s; if (s.findRedundantConnection(e) != exp) ok = false;
    }
    puts(ok ? "OK 684" : "FAIL 684");
}
