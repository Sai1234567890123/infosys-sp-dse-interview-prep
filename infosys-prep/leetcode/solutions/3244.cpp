// LC 3244 Shortest Distance After Road Addition Queries II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> shortestDistanceAfterQueries(int n, vector<vector<int>>& queries) {
        // Roads never cross, so the shortest path is a chain of cities 0 -> ... -> n-1 where
        // nxt[i] is the farthest jump from i. A new road u -> v removes every chain city between u and v.
        vector<int> nxt(n);
        for (int i = 0; i < n; i++) nxt[i] = i + 1;
        int edges = n - 1;                              // edges on the current chain = answer
        vector<int> ans;
        for (auto& q : queries) {
            int u = q[0], v = q[1];
            if (nxt[u] != -1 && nxt[u] < v) {           // u is on the chain and the road is a real shortcut
                int j = nxt[u];
                while (j < v) {                         // drop chain cities strictly between u and v
                    int t = nxt[j];
                    nxt[j] = -1;                        // -1 = removed (each city is removed at most once)
                    edges--;
                    j = t;
                }
                nxt[u] = v;
            }                                           // otherwise the road lies inside an existing shortcut
            ans.push_back(edges);
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(int n, vector<vector<int>>& qs) {
    vector<vector<int>> g(n); for (int i = 0; i + 1 < n; i++) g[i].push_back(i + 1);
    vector<int> res;
    for (auto& q : qs) {
        g[q[0]].push_back(q[1]);
        vector<int> d(n, -1); queue<int> bq; bq.push(0); d[0] = 0;
        while (!bq.empty()) { int u = bq.front(); bq.pop(); for (int v : g[u]) if (d[v] < 0) { d[v] = d[u] + 1; bq.push(v); } }
        res.push_back(d[n - 1]);
    }
    return res;
}
int main() {
    bool ok = true;
    auto check = [&](int n, vector<vector<int>> q, vector<int> exp, const char* name) {
        if (Solution().shortestDistanceAfterQueries(n, q) != exp) { ok = false; cout << name << " failed\n"; }
    };
    check(5, {{2,4},{0,2},{0,4}}, {3,2,1}, "ex1");
    check(4, {{0,3},{0,2}}, {1,1}, "ex2");
    mt19937 rng(3244);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 3 + rng() % 10; vector<vector<int>> q;
        for (int tries = 0; tries < 30; tries++) {
            int u = rng() % n, v = rng() % n; if (u > v) swap(u, v); if (v - u <= 1) continue;
            bool bad = false;
            for (auto& e : q) {
                if (e[0] == u && e[1] == v) bad = true;
                if (e[0] < u && u < e[1] && e[1] < v) bad = true;     // crossing
                if (u < e[0] && e[0] < v && v < e[1]) bad = true;
            }
            if (!bad) q.push_back({u, v});
        }
        if (q.empty()) continue;
        check(n, q, brute(n, q), "brute");
    }
    cout << (ok ? "OK 3244" : "FAIL 3244") << "\n";
}
