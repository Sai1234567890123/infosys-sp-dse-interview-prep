// LC 2368 Reachable Nodes With Restrictions
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int reachableNodes(int n, vector<vector<int>>& edges, vector<int>& restricted) {
        vector<vector<int>> adj(n);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        vector<char> seen(n, 0);
        for (int r : restricted) seen[r] = 1;          // treat restricted nodes as already visited
        queue<int> q; q.push(0); seen[0] = 1;
        int cnt = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop(); cnt++;
            for (int v : adj[u]) if (!seen[v]) { seen[v] = 1; q.push(v); }
        }
        return cnt;
    }
};
// ---- tests ----
int brute(int n, const vector<vector<int>>& e, const vector<int>& r) {   // DSU on allowed edges
    set<int> bad(r.begin(), r.end()); vector<int> p(n); iota(p.begin(), p.end(), 0);
    function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
    for (auto& ed : e) if (!bad.count(ed[0]) && !bad.count(ed[1])) p[f(ed[0])] = f(ed[1]);
    int c = 0; for (int v = 0; v < n; v++) if (!bad.count(v) && f(v) == f(0)) c++;
    return c;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{0,1},{1,2},{3,1},{4,0},{0,5},{5,6}}; vector<int> r{4,5}; ok &= Solution().reachableNodes(7, e, r) == 4; }
    { vector<vector<int>> e{{0,1},{0,2},{0,5},{0,4},{3,2},{6,5}}; vector<int> r{4,2,1}; ok &= Solution().reachableNodes(7, e, r) == 3; }
    mt19937 rng(139);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 10; vector<vector<int>> e;
        for (int v = 1; v < n; v++) e.push_back({v, (int)(rng() % v)});
        vector<int> cand(n - 1); iota(cand.begin(), cand.end(), 1); shuffle(cand.begin(), cand.end(), rng);
        vector<int> r(cand.begin(), cand.begin() + 1 + rng() % (n - 1));
        if (Solution().reachableNodes(n, e, r) != brute(n, e, r)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2368" : "FAIL 2368") << "\n";
}
