// LC 2492 Minimum Score of a Path Between Two Cities
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minScore(int n, vector<vector<int>>& roads) {
        // Paths may repeat roads, so any road in the component of city 1 (which also holds n)
        // can be added to a 1 -> n walk. The answer is the smallest road in that component.
        vector<vector<pair<int,int>>> adj(n + 1);
        for (auto &r : roads) { adj[r[0]].push_back({r[1], r[2]}); adj[r[1]].push_back({r[0], r[2]}); }
        vector<bool> vis(n + 1, false);
        int best = INT_MAX;
        queue<int> q; q.push(1); vis[1] = true;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto [v, d] : adj[u]) {
                best = min(best, d);              // every road touching the component counts
                if (!vis[v]) { vis[v] = true; q.push(v); }
            }
        }
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    { vector<vector<int>> r{{1,2,9},{2,3,6},{2,4,5},{1,4,7}}; if (s.minScore(4, r) != 5) ok = false; }
    { vector<vector<int>> r{{1,2,2},{1,3,4},{3,4,7}}; if (s.minScore(4, r) != 2) ok = false; }
    mt19937 rng(35);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 7 + 2; vector<vector<int>> r; set<pair<int,int>> used;
        // guarantee a 1 .. n path, then add random roads
        vector<int> path{1}; for (int v = 2; v < n; v++) if (rng() % 2) path.push_back(v); path.push_back(n);
        for (size_t i = 0; i + 1 < path.size(); i++) { r.push_back({path[i], path[i + 1], (int)(rng() % 20 + 1)}); used.insert(minmax(path[i], path[i + 1])); }
        for (int a = 1; a <= n; a++) for (int b = a + 1; b <= n; b++) if (!used.count({a, b}) && rng() % 4 == 0) r.push_back({a, b, (int)(rng() % 20 + 1)});
        // brute: minimum score walk = Dijkstra-like "bottleneck" over states (node, current min score); small values
        vector<vector<char>> reach(n + 1, vector<char>(21, 0)); queue<pair<int,int>> q;
        for (auto &e : r) for (int k = 0; k < 2; k++) { int a = k ? e[1] : e[0], b = k ? e[0] : e[1]; if (a == 1 && !reach[b][e[2]]) { reach[b][e[2]] = 1; q.push({b, e[2]}); } }
        while (!q.empty()) { auto [u, m] = q.front(); q.pop();
            for (auto &e : r) for (int k = 0; k < 2; k++) { int a = k ? e[1] : e[0], b = k ? e[0] : e[1]; int nm = min(m, e[2]); if (a == u && !reach[b][nm]) { reach[b][nm] = 1; q.push({b, nm}); } } }
        int e = 0; for (int m = 1; m <= 20; m++) if (reach[n][m]) { e = m; break; }
        if (s.minScore(n, r) != e) ok = false;
    }
    puts(ok ? "OK 2492" : "FAIL 2492");
}
