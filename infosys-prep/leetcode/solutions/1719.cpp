// LC 1719 Number Of Ways To Reconstruct A Tree
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int checkWays(vector<vector<int>>& pairs) {
        const int N = 501;
        vector<vector<char>> adj(N, vector<char>(N, 0));
        vector<vector<int>> nb(N);
        vector<int> deg(N, 0);
        for (auto& p : pairs) {
            adj[p[0]][p[1]] = adj[p[1]][p[0]] = 1;
            nb[p[0]].push_back(p[1]); nb[p[1]].push_back(p[0]);
            deg[p[0]]++; deg[p[1]]++;
        }
        vector<int> nodes;
        for (int v = 1; v < N; v++) if (deg[v]) nodes.push_back(v);
        int n = nodes.size(), root = -1;
        for (int v : nodes) if (deg[v] == n - 1) { root = v; break; }   // root is paired with everyone
        if (root == -1) return 0;
        int res = 1;
        for (int v : nodes) {
            if (v == root) continue;
            // parent = the neighbour with the smallest degree that is still >= deg[v]
            // (an ancestor is paired with everything v is paired with, plus more)
            int par = -1;
            for (int u : nb[v])
                if (deg[u] >= deg[v] && (par == -1 || deg[u] < deg[par])) par = u;
            if (par == -1) return 0;
            for (int w : nb[v])                                   // v's pairs must all be pairs of its parent
                if (w != par && !adj[par][w]) return 0;
            if (deg[par] == deg[v]) res = 2;                      // v and its parent could swap places
        }
        return res;
    }
};
// ---- tests ----
// brute: try every parent array over the node set, count trees whose ancestor pairs equal the input
int brute(vector<vector<int>>& pairs) {
    set<int> s; set<pair<int,int>> P;
    for (auto& p : pairs) { s.insert(p[0]); s.insert(p[1]); P.insert({p[0], p[1]}); }
    vector<int> v(s.begin(), s.end()); int n = v.size(), ways = 0;
    vector<int> par(n);
    function<void(int)> rec = [&](int i) {
        if (i == n) {
            int roots = 0; for (int j = 0; j < n; j++) if (par[j] == -1) roots++;
            if (roots != 1) return;
            set<pair<int,int>> got;
            for (int j = 0; j < n; j++) {
                int c = par[j], steps = 0;
                while (c != -1 && steps <= n) { got.insert({min(v[j], v[c]), max(v[j], v[c])}); c = par[c]; steps++; }
                if (steps > n) return;                        // cycle
            }
            if (got == P) ways++;
            return;
        }
        for (int p = -1; p < n; p++) if (p != i) { par[i] = p; rec(i + 1); }
    };
    rec(0);
    return min(ways, 2);
}
int main() {
    bool ok = true;
    auto check = [&](vector<vector<int>> p, int exp, const char* name) {
        int r = Solution().checkWays(p); if (r != exp) { ok = false; cout << name << " got " << r << " exp " << exp << "\n"; }
    };
    check({{1,2},{2,3}}, 1, "ex1");
    check({{1,2},{2,3},{1,3}}, 2, "ex2");
    check({{1,2},{2,3},{2,4},{1,5}}, 0, "ex3");
    mt19937 rng(1719);
    for (int it = 0; it < 600 && ok; it++) {
        int n = 2 + rng() % 4;
        vector<int> lab(9); iota(lab.begin(), lab.end(), 1); shuffle(lab.begin(), lab.end(), rng);
        vector<int> par(n, -1); for (int i = 1; i < n; i++) par[i] = rng() % i;   // random rooted tree
        set<pair<int,int>> P;
        for (int i = 0; i < n; i++) for (int c = par[i]; c != -1; c = par[c]) P.insert({min(lab[i], lab[c]), max(lab[i], lab[c])});
        vector<pair<int,int>> pv(P.begin(), P.end());
        int mode = rng() % 3;
        if (mode == 1 && pv.size() > 1) pv.erase(pv.begin() + rng() % pv.size());          // drop a pair
        if (mode == 2) { int a = lab[rng() % n], b = lab[rng() % n]; if (a != b) pv.push_back({min(a, b), max(a, b)}); }
        sort(pv.begin(), pv.end()); pv.erase(unique(pv.begin(), pv.end()), pv.end());
        vector<vector<int>> p; for (auto& [a, b] : pv) p.push_back({a, b});
        check(p, brute(p), "brute");
    }
    cout << (ok ? "OK 1719" : "FAIL 1719") << "\n";
}
