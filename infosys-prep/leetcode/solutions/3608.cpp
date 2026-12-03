// LC 3608 Minimum Time for K Connected Components
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par;
    int find(int x) { return par[x] == x ? x : par[x] = find(par[x]); }
public:
    int minTime(int n, vector<vector<int>>& edges, int k) {
        par.resize(n); iota(par.begin(), par.end(), 0);
        // add edges from latest removal time to earliest (reverse the removal process)
        sort(edges.begin(), edges.end(), [](auto& a, auto& b) { return a[2] > b[2]; });
        int comps = n;
        for (auto& e : edges) {
            int a = find(e[0]), b = find(e[1]);
            if (a == b) continue;
            if (comps - 1 < k) return e[2];   // keeping this edge drops below k, so it must be removed: t = its time
            par[a] = b; comps--;
        }
        return 0;                             // even with every edge present we have >= k components
    }
};
// ---- tests ----
int comps(int n, const vector<vector<int>>& e, int t) {
    vector<int> p(n); iota(p.begin(), p.end(), 0);
    function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
    int c = n;
    for (auto& x : e) if (x[2] > t) { int a = f(x[0]), b = f(x[1]); if (a != b) { p[a] = b; c--; } }
    return c;
}
int brute(int n, vector<vector<int>> e, int k) {
    for (int t = 0; ; t++) if (comps(n, e, t) >= k) return t;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{0,1,3}}; ok &= Solution().minTime(2, e, 2) == 3; }
    { vector<vector<int>> e{{0,1,2},{1,2,4}}; ok &= Solution().minTime(3, e, 3) == 4; }
    { vector<vector<int>> e{{0,2,5}}; ok &= Solution().minTime(3, e, 2) == 0; }
    if (!ok) { cout << "FAIL 3608 examples\n"; return 0; }
    mt19937 rng(17);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 7; vector<vector<int>> e; set<pair<int,int>> used;
        int m = rng() % 10;
        for (int j = 0; j < m; j++) {
            int u = rng() % n, v = rng() % n; if (u == v) continue;
            if (used.count({min(u,v), max(u,v)})) continue;
            used.insert({min(u,v), max(u,v)});
            e.push_back({u, v, 1 + (int)(rng() % 6)});
        }
        int k = 1 + rng() % n;
        auto e2 = e;
        if (Solution().minTime(n, e2, k) != brute(n, e, k)) { ok = false; break; }
    }
    cout << (ok ? "OK 3608" : "FAIL 3608 brute") << "\n";
}
