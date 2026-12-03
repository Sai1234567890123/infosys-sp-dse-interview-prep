// LC 1489 Find Critical and Pseudo-Critical Edges in Minimum Spanning Tree
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par;
    int find(int x) { return par[x] == x ? x : par[x] = find(par[x]); }
    bool unite(int a, int b) { a = find(a); b = find(b); if (a == b) return false; par[a] = b; return true; }
    // Kruskal over edges in sorted order; skip = edge to leave out, force = edge to take first
    int mst(int n, vector<vector<int>>& e, vector<int>& order, int skip, int force) {
        par.assign(n, 0); iota(par.begin(), par.end(), 0);
        int w = 0, used = 0;
        if (force != -1) { unite(e[force][0], e[force][1]); w += e[force][2]; used++; }
        for (int i : order) {
            if (i == skip || i == force) continue;
            if (unite(e[i][0], e[i][1])) { w += e[i][2]; used++; }
        }
        return used == n - 1 ? w : INT_MAX;            // INT_MAX = graph became disconnected
    }
public:
    vector<vector<int>> findCriticalAndPseudoCriticalEdges(int n, vector<vector<int>>& edges) {
        int m = edges.size();
        vector<int> order(m);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return edges[a][2] < edges[b][2]; });
        int best = mst(n, edges, order, -1, -1);
        vector<int> critical, pseudo;
        for (int i = 0; i < m; i++) {
            if (mst(n, edges, order, i, -1) > best) critical.push_back(i);     // without it the MST gets worse
            else if (mst(n, edges, order, -1, i) == best) pseudo.push_back(i); // some MST can contain it
        }
        return {critical, pseudo};
    }
};
// ---- tests ----
// brute: enumerate every spanning tree (subsets of n-1 edges), find all minimum ones
vector<vector<int>> brute(int n, vector<vector<int>>& e) {
    int m = e.size(), best = INT_MAX; vector<int> inAll(m, 1), inSome(m, 0);
    vector<int> masks;
    for (int s = 0; s < (1 << m); s++) {
        if (__builtin_popcount(s) != n - 1) continue;
        vector<int> p(n); iota(p.begin(), p.end(), 0);
        function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
        bool tree = true; int w = 0;
        for (int i = 0; i < m; i++) if (s >> i & 1) { int a = f(e[i][0]), b = f(e[i][1]); if (a == b) tree = false; else p[a] = b; w += e[i][2]; }
        if (!tree) continue;
        if (w < best) { best = w; masks.clear(); }
        if (w == best) masks.push_back(s);
    }
    for (int s : masks) for (int i = 0; i < m; i++) { if (s >> i & 1) inSome[i] = 1; else inAll[i] = 0; }
    vector<vector<int>> r(2);
    for (int i = 0; i < m; i++) { if (inAll[i]) r[0].push_back(i); else if (inSome[i]) r[1].push_back(i); }
    return r;
}
int main() {
    bool ok = true;
    auto check = [&](int n, vector<vector<int>> e, vector<vector<int>> exp, const char* name) {
        auto r = Solution().findCriticalAndPseudoCriticalEdges(n, e);
        for (auto& v : r) sort(v.begin(), v.end());
        for (auto& v : exp) sort(v.begin(), v.end());
        if (r != exp) { ok = false; cout << name << " failed\n"; }
    };
    check(5, {{0,1,1},{1,2,1},{2,3,2},{0,3,2},{0,4,3},{3,4,3},{1,4,6}}, {{0,1},{2,3,4,5}}, "ex1");
    check(4, {{0,1,1},{1,2,1},{2,3,1},{0,3,1}}, {{},{0,1,2,3}}, "ex2");
    mt19937 rng(1489);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 4;
        vector<pair<int,int>> all; for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) all.push_back({a, b});
        shuffle(all.begin(), all.end(), rng);
        int m = 1 + rng() % all.size(); vector<vector<int>> e;
        for (int i = 0; i < m; i++) e.push_back({all[i].first, all[i].second, 1 + (int)(rng() % 3)});
        // keep only connected graphs
        vector<int> p(n); iota(p.begin(), p.end(), 0);
        function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
        int comps = n; for (auto& x : e) { int a = f(x[0]), b = f(x[1]); if (a != b) { p[a] = b; comps--; } }
        if (comps != 1) continue;
        check(n, e, brute(n, e), "brute");
    }
    cout << (ok ? "OK 1489" : "FAIL 1489") << "\n";
}
