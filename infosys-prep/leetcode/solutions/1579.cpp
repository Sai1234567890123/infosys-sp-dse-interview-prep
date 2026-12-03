// LC 1579 Remove Max Number of Edges to Keep Graph Fully Traversable
#include <bits/stdc++.h>
using namespace std;
struct DSU {
    vector<int> p; int comps;
    DSU(int n) : p(n + 1), comps(n) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) { a = find(a); b = find(b); if (a == b) return false; p[a] = b; comps--; return true; }
};
class Solution {
public:
    int maxNumEdgesToRemove(int n, vector<vector<int>>& edges) {
        DSU alice(n), bob(n);
        int used = 0;
        // shared edges first: one type-3 edge can replace a type-1 and a type-2 edge
        for (auto& e : edges) if (e[0] == 3) {
            bool a = alice.unite(e[1], e[2]);
            bob.unite(e[1], e[2]);           // same structure for both, so a == b
            if (a) used++;
        }
        for (auto& e : edges) {
            if (e[0] == 1 && alice.unite(e[1], e[2])) used++;
            if (e[0] == 2 && bob.unite(e[1], e[2])) used++;
        }
        if (alice.comps != 1 || bob.comps != 1) return -1;
        return (int)edges.size() - used;      // everything not needed can be removed
    }
};
// ---- tests ----
int brute(int n, const vector<vector<int>>& e) {
    int E = e.size(), best = -1;
    for (int mask = 0; mask < (1 << E); mask++) {   // mask = kept edges
        DSU a(n), b(n);
        for (int i = 0; i < E; i++) if (mask >> i & 1) {
            if (e[i][0] != 2) a.unite(e[i][1], e[i][2]);
            if (e[i][0] != 1) b.unite(e[i][1], e[i][2]);
        }
        if (a.comps == 1 && b.comps == 1) best = max(best, E - __builtin_popcount(mask));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{3,1,2},{3,2,3},{1,1,3},{1,2,4},{1,1,2},{2,3,4}}; ok &= Solution().maxNumEdgesToRemove(4, e) == 2; }
    { vector<vector<int>> e{{3,1,2},{3,2,3},{1,1,4},{2,1,4}}; ok &= Solution().maxNumEdgesToRemove(4, e) == 0; }
    { vector<vector<int>> e{{3,2,3},{1,1,2},{2,3,4}}; ok &= Solution().maxNumEdgesToRemove(4, e) == -1; }
    if (!ok) { cout << "FAIL 1579 examples\n"; return 0; }
    mt19937 rng(83);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 5; set<vector<int>> s; int E = 1 + rng() % 10;
        for (int i = 0; i < E * 3 && (int)s.size() < E; i++) { int u = 1 + rng() % n, v = 1 + rng() % n; if (u < v) s.insert({1 + (int)(rng() % 3), u, v}); }
        if (s.empty()) continue;
        vector<vector<int>> e(s.begin(), s.end()); shuffle(e.begin(), e.end(), rng);
        if (Solution().maxNumEdgesToRemove(n, e) != brute(n, e)) { ok = false; break; }
    }
    cout << (ok ? "OK 1579" : "FAIL 1579 brute") << "\n";
}
