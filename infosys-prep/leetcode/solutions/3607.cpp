// LC 3607 Power Grid Maintenance
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> parent;
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }
public:
    vector<int> processQueries(int c, vector<vector<int>>& connections, vector<vector<int>>& queries) {
        parent.resize(c + 1);
        iota(parent.begin(), parent.end(), 0);
        for (auto& e : connections) parent[find(e[0])] = find(e[1]);   // grids never change: build once
        // per grid: min-heap of station ids; offline ids are removed lazily when they reach the top
        vector<priority_queue<int, vector<int>, greater<int>>> heap(c + 1);
        for (int v = 1; v <= c; v++) heap[find(v)].push(v);
        vector<bool> online(c + 1, true);
        vector<int> res;
        for (auto& q : queries) {
            int x = q[1];
            if (q[0] == 2) { online[x] = false; continue; }
            if (online[x]) { res.push_back(x); continue; }   // x itself can answer
            auto& h = heap[find(x)];
            while (!h.empty() && !online[h.top()]) h.pop();  // each id is popped at most once overall
            res.push_back(h.empty() ? -1 : h.top());
        }
        return res;
    }
};
// ---- tests ----
vector<int> brute(int c, const vector<vector<int>>& con, const vector<vector<int>>& qs) {
    vector<vector<int>> g(c + 1); for (auto &e : con) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
    vector<bool> on(c + 1, true); vector<int> res;
    for (auto &q : qs) {
        int x = q[1]; if (q[0] == 2) { on[x] = false; continue; }
        if (on[x]) { res.push_back(x); continue; }
        vector<bool> vis(c + 1, false); queue<int> bq; bq.push(x); vis[x] = true; int best = INT_MAX;
        while (!bq.empty()) { int u = bq.front(); bq.pop(); if (on[u]) best = min(best, u); for (int v : g[u]) if (!vis[v]) { vis[v] = true; bq.push(v); } }
        res.push_back(best == INT_MAX ? -1 : best);
    }
    return res;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{1,2},{2,3},{3,4},{4,5}}, q{{1,3},{2,1},{1,1},{2,2},{1,2}}; ok &= Solution().processQueries(5, e, q) == vector<int>{3,2,3}; }
    { vector<vector<int>> e{}, q{{1,1},{2,1},{1,1}}; ok &= Solution().processQueries(3, e, q) == vector<int>{1,-1}; }
    mt19937 rng(71);
    for (int it = 0; it < 400 && ok; it++) {
        int c = 1 + rng() % 8; vector<vector<int>> e, q;
        for (int a = 1; a <= c; a++) for (int b = a + 1; b <= c; b++) if (rng() % 4 == 0) e.push_back({a, b});
        int k = 1 + rng() % 12; for (int i = 0; i < k; i++) q.push_back({1 + (int)(rng() % 2), 1 + (int)(rng() % c)});
        if (Solution().processQueries(c, e, q) != brute(c, e, q)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3607" : "FAIL 3607") << "\n";
}
