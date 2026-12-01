// LC 1319 Number of Operations to Make Network Connected
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par;
    int find(int x) { while (par[x] != x) x = par[x] = par[par[x]]; return x; }
public:
    int makeConnected(int n, vector<vector<int>>& connections) {
        if ((int)connections.size() < n - 1) return -1;   // a connected graph needs n-1 cables
        par.resize(n); iota(par.begin(), par.end(), 0);
        int comps = n;
        for (auto &c : connections) {
            int a = find(c[0]), b = find(c[1]);
            if (a != b) { par[a] = b; comps--; }
        }
        return comps - 1;   // enough spare cables exist; one move joins two components
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { Solution s; vector<vector<int>> c{{0,1},{0,2},{1,2}}; if (s.makeConnected(4, c) != 1) ok = false; }
    { Solution s; vector<vector<int>> c{{0,1},{0,2},{0,3},{1,2},{1,3}}; if (s.makeConnected(6, c) != 2) ok = false; }
    { Solution s; vector<vector<int>> c{{0,1},{0,2},{0,3},{1,2}}; if (s.makeConnected(6, c) != -1) ok = false; }
    mt19937 rng(25);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 8 + 1; vector<vector<int>> c; vector<vector<int>> adj(n);
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (rng() % 3 == 0) { c.push_back({i, j}); adj[i].push_back(j); adj[j].push_back(i); }
        if (c.empty()) continue;
        // brute: BFS components, then check spare-cable count
        vector<int> vis(n, 0); int comps = 0;
        for (int i = 0; i < n; i++) if (!vis[i]) { comps++; queue<int> q; q.push(i); vis[i] = 1; while (!q.empty()) { int u = q.front(); q.pop(); for (int v : adj[u]) if (!vis[v]) { vis[v] = 1; q.push(v); } } }
        int spare = (int)c.size() - (n - comps);
        int e = spare >= comps - 1 ? comps - 1 : -1;
        Solution s; if (s.makeConnected(n, c) != e) ok = false;
    }
    puts(ok ? "OK 1319" : "FAIL 1319");
}
