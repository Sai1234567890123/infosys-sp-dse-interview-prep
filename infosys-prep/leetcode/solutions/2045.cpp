// LC 2045 Second Minimum Time to Reach Destination
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int secondMinimum(int n, vector<vector<int>>& edges, int time, int change) {
        vector<vector<int>> g(n + 1);
        for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
        // every edge costs the same, so travel time only depends on the NUMBER of edges.
        // BFS keeping the shortest and the strictly second-shortest edge count per node.
        vector<int> d1(n + 1, INT_MAX), d2(n + 1, INT_MAX);
        queue<pair<int,int>> q;
        d1[1] = 0; q.push({1, 0});
        while (!q.empty()) {
            auto [u, d] = q.front(); q.pop();
            for (int v : g[u]) {
                int nd = d + 1;
                if (nd < d1[v]) { d1[v] = nd; q.push({v, nd}); }
                else if (nd > d1[v] && nd < d2[v]) { d2[v] = nd; q.push({v, nd}); }
            }
        }
        int steps = d2[n];
        // convert edge count to time, waiting for green when the light is red
        int t = 0;
        for (int i = 0; i < steps; i++) {
            if ((t / change) % 2 == 1) t = (t / change + 1) * change;   // red: wait for next green
            t += time;
        }
        return t;
    }
};
// ---- tests ----
int brute(int n, vector<vector<int>>& edges, int time, int change) {
    vector<vector<int>> g(n + 1);
    for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
    vector<char> cur(n + 1, 0); cur[1] = 1; vector<int> lens;
    for (int L = 1; L <= 4 * n + 4 && lens.size() < 2; L++) {   // walk lengths reaching n
        vector<char> nx(n + 1, 0);
        for (int u = 1; u <= n; u++) if (cur[u]) for (int v : g[u]) nx[v] = 1;
        cur = nx; if (cur[n]) lens.push_back(L);
    }
    int t = 0;
    for (int i = 0; i < lens[1]; i++) { if ((t / change) % 2) t = (t / change + 1) * change; t += time; }
    return t;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{1,2},{1,3},{1,4},{3,4},{4,5}}; if (Solution().secondMinimum(5, e, 3, 5) != 13) { ok = false; cout << "FAIL 2045 ex1\n"; } }
    { vector<vector<int>> e{{1,2}}; if (Solution().secondMinimum(2, e, 3, 2) != 11) { ok = false; cout << "FAIL 2045 ex2\n"; } }
    mt19937 rng(22);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 7 + 2; set<pair<int,int>> es;
        for (int v = 2; v <= n; v++) { int u = rng() % (v - 1) + 1; es.insert({u, v}); }   // random tree
        int extra = rng() % 4; for (int i = 0; i < extra; i++) { int a = rng() % n + 1, b = rng() % n + 1; if (a != b) es.insert({min(a, b), max(a, b)}); }
        vector<vector<int>> e; for (auto [a, b] : es) e.push_back({a, b});
        int tm = rng() % 5 + 1, ch = rng() % 5 + 1;
        if (Solution().secondMinimum(n, e, tm, ch) != brute(n, e, tm, ch)) { ok = false; cout << "FAIL 2045 brute\n"; break; }
    }
    if (ok) cout << "OK 2045\n";
}
