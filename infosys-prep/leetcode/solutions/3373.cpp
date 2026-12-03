// LC 3373 Maximize the Number of Target Nodes After Connecting Trees II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // 2-colour a tree by depth parity (BFS); returns the colours, cnt[c] = nodes of colour c
    vector<int> color(vector<vector<int>>& edges, int cnt[2]) {
        int n = edges.size() + 1;
        vector<vector<int>> g(n);
        for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
        vector<int> col(n, -1); col[0] = 0;
        queue<int> q; q.push(0);
        cnt[0] = cnt[1] = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop(); cnt[col[u]]++;
            for (int v : g[u]) if (col[v] == -1) { col[v] = col[u] ^ 1; q.push(v); }
        }
        return col;
    }
public:
    vector<int> maxTargetNodes(vector<vector<int>>& edges1, vector<vector<int>>& edges2) {
        int c1[2], c2[2];
        vector<int> col1 = color(edges1, c1);
        color(edges2, c2);
        // even distance in a tree <=> same colour. Tree 2 contributes the larger colour class:
        // we can attach i to a node whose colour makes that class "odd distance from the bridge end".
        int bonus = max(c2[0], c2[1]);
        vector<int> res(col1.size());
        for (size_t i = 0; i < col1.size(); i++) res[i] = c1[col1[i]] + bonus;
        return res;
    }
};
// ---- tests ----
vector<int> brute(const vector<vector<int>>& e1, const vector<vector<int>>& e2) {
    int n = e1.size() + 1, m = e2.size() + 1; vector<int> res(n);
    for (int i = 0; i < n; i++) {
        int best = 0;
        for (int j = 0; j < m; j++) {
            vector<vector<int>> g(n + m);
            for (auto& e : e1) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
            for (auto& e : e2) { g[n + e[0]].push_back(n + e[1]); g[n + e[1]].push_back(n + e[0]); }
            g[i].push_back(n + j); g[n + j].push_back(i);
            vector<int> d(n + m, -1); d[i] = 0; queue<int> q; q.push(i); int cnt = 0;
            while (!q.empty()) { int u = q.front(); q.pop(); if (d[u] % 2 == 0) cnt++; for (int v : g[u]) if (d[v] < 0) { d[v] = d[u] + 1; q.push(v); } }
            best = max(best, cnt);
        }
        res[i] = best;
    }
    return res;
}
int main() {
    bool ok = true;
    { vector<vector<int>> a{{0,1},{0,2},{2,3},{2,4}}, b{{0,1},{0,2},{0,3},{2,7},{1,4},{4,5},{4,6}}; ok &= Solution().maxTargetNodes(a, b) == vector<int>{8,7,7,8,8}; }
    { vector<vector<int>> a{{0,1},{0,2},{0,3},{0,4}}, b{{0,1},{1,2},{2,3}}; ok &= Solution().maxTargetNodes(a, b) == vector<int>{3,6,6,6,6}; }
    if (!ok) { cout << "FAIL 3373 examples\n"; return 0; }
    mt19937 rng(61);
    auto randTree = [&](int n) { vector<vector<int>> e; for (int v = 1; v < n; v++) e.push_back({(int)(rng() % v), v}); return e; };
    for (int it = 0; it < 300; it++) {
        auto a = randTree(2 + rng() % 7), b = randTree(2 + rng() % 7);
        if (Solution().maxTargetNodes(a, b) != brute(a, b)) { ok = false; break; }
    }
    cout << (ok ? "OK 3373" : "FAIL 3373 brute") << "\n";
}
