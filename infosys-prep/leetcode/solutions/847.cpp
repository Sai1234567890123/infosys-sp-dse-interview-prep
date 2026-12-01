// LC 847 Shortest Path Visiting All Nodes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int shortestPathLength(vector<vector<int>>& graph) {
        int n = graph.size(), full = (1 << n) - 1;
        // state = (current node, set of visited nodes); BFS from all start nodes at once
        vector<vector<int>> dist(n, vector<int>(1 << n, -1));
        queue<pair<int, int>> q;
        for (int i = 0; i < n; i++) { dist[i][1 << i] = 0; q.push({i, 1 << i}); }
        while (!q.empty()) {
            auto [u, mask] = q.front(); q.pop();
            if (mask == full) return dist[u][mask];   // first time BFS sees a full mask = shortest
            for (int v : graph[u]) {
                int nm = mask | (1 << v);
                if (dist[v][nm] == -1) { dist[v][nm] = dist[u][mask] + 1; q.push({v, nm}); }
            }
        }
        return 0;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g) {
    int n = g.size(); vector<vector<int>> d(n, vector<int>(n, 1e9));
    for (int i = 0; i < n; i++) { d[i][i] = 0; for (int j : g[i]) d[i][j] = 1; }
    for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    vector<int> p(n); iota(p.begin(), p.end(), 0); int best = 1e9;
    do { int s = 0; for (int i = 1; i < n; i++) s += d[p[i - 1]][p[i]]; best = min(best, s); } while (next_permutation(p.begin(), p.end()));
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> a = {{1,2,3},{0},{0},{0}}, b = {{1},{0,2,4},{1,3,4},{2},{1,2}};
    if (Solution().shortestPathLength(a) != 4) { ok = false; cout << "FAIL 847 ex1\n"; }
    if (Solution().shortestPathLength(b) != 4) { ok = false; cout << "FAIL 847 ex2\n"; }
    mt19937 rng(13);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 7 + 1; set<pair<int, int>> e;
        for (int i = 1; i < n; i++) e.insert({(int)(rng() % i), i});   // random tree keeps it connected
        int extra = rng() % 4; while (extra--) { int x = rng() % n, y = rng() % n; if (x != y) e.insert({min(x, y), max(x, y)}); }
        vector<vector<int>> g(n); for (auto [x, y] : e) { g[x].push_back(y); g[y].push_back(x); }
        if (brute(g) != Solution().shortestPathLength(g)) { ok = false; cout << "FAIL 847 brute\n"; }
    }
    if (ok) cout << "OK 847\n";
}
