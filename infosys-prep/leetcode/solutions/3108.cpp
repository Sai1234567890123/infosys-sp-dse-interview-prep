// LC 3108 Minimum Cost Walk in Weighted Graph
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> parent;
    int find(int x) { while (parent[x] != x) x = parent[x] = parent[parent[x]]; return x; }
public:
    vector<int> minimumCost(int n, vector<vector<int>>& edges, vector<vector<int>>& query) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        for (auto& e : edges) parent[find(e[0])] = find(e[1]);
        // a walk may repeat edges, so inside a component it can pick up every edge: AND only shrinks
        vector<int> andAll(n, -1);                       // -1 = all bits set
        for (auto& e : edges) { int r = find(e[0]); andAll[r] &= e[2]; }
        vector<int> ans;
        for (auto& q : query) {
            int a = find(q[0]), b = find(q[1]);
            ans.push_back(a == b ? andAll[a] : -1);      // different components: no walk at all
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(int n, vector<vector<int>> edges, vector<vector<int>> query) {   // BFS over (node, AND so far)
    vector<int> res;
    for (auto& q : query) {
        set<pair<int,int>> seen; queue<pair<int,int>> Q;
        for (auto& e : edges) for (int d = 0; d < 2; d++) if (e[d] == q[0]) { pair<int,int> st{e[1 - d], e[2]}; if (seen.insert(st).second) Q.push(st); }
        int best = INT_MAX;
        while (!Q.empty()) { auto [u, v] = Q.front(); Q.pop(); if (u == q[1]) best = min(best, v);
            for (auto& e : edges) for (int d = 0; d < 2; d++) if (e[d] == u) { pair<int,int> st{e[1 - d], v & e[2]}; if (seen.insert(st).second) Q.push(st); } }
        res.push_back(best == INT_MAX ? -1 : best);
    }
    return res;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{0,1,7},{1,3,7},{1,2,1}}, q{{0,3},{3,4}}; ok &= Solution().minimumCost(5, e, q) == vector<int>({1,-1}); }
    { vector<vector<int>> e{{0,2,7},{0,1,15},{1,2,6},{1,2,1}}, q{{1,2}}; ok &= Solution().minimumCost(3, e, q) == vector<int>({0}); }
    mt19937 rng(34);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 6, E = rng() % 7; vector<vector<int>> e;
        for (int i = 0; i < E; i++) { int u = rng() % n, v = rng() % n; if (u == v) continue; e.push_back({u, v, (int)(rng() % 16)}); }
        vector<vector<int>> q; for (int i = 0; i < 4; i++) { int s = rng() % n, t = rng() % n; if (s != t) q.push_back({s, t}); }
        if (q.empty()) continue;
        if (Solution().minimumCost(n, e, q) != brute(n, e, q)) ok = false;
    }
    cout << (ok ? "OK 3108" : "FAIL 3108") << "\n";
}
