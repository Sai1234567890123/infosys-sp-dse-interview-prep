// LC 1971 Find if Path Exists in Graph
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool validPath(int n, vector<vector<int>>& edges, int source, int destination) {
        vector<vector<int>> adj(n);
        for (auto &e : edges) {            // undirected graph
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }
        vector<bool> seen(n, false);
        queue<int> q;
        q.push(source);
        seen[source] = true;
        while (!q.empty()) {               // BFS from source
            int u = q.front(); q.pop();
            if (u == destination) return true;
            for (int v : adj[u])
                if (!seen[v]) { seen[v] = true; q.push(v); }
        }
        return false;
    }
};
// ---- tests ----
bool brute(int n, const vector<vector<int>>& e, int s, int d) {
    vector<int> p(n); iota(p.begin(), p.end(), 0);
    function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
    for (auto &x : e) p[f(x[0])] = f(x[1]);
    return f(s) == f(d);
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{0,1},{1,2},{2,0}}; ok &= Solution().validPath(3, e, 0, 2) == true; }
    { vector<vector<int>> e{{0,1},{0,2},{3,5},{5,4},{4,3}}; ok &= Solution().validPath(6, e, 0, 5) == false; }
    mt19937 rng(1971);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 8; set<pair<int,int>> es; int m = rng() % 8;
        for (int k = 0; k < m && n > 1; k++) { int a = rng() % n, b = rng() % n; if (a != b && !es.count({b, a})) es.insert({a, b}); }
        vector<vector<int>> e; for (auto &x : es) e.push_back({x.first, x.second});
        int s = rng() % n, d = rng() % n;
        if (Solution().validPath(n, e, s, d) != brute(n, e, s, d)) ok = false;
    }
    cout << (ok ? "OK 1971" : "FAIL 1971") << "\n";
}
