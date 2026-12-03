// LC 1617 Count Subtrees With Max Distance Between Cities
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> countSubgraphsForEachDiameter(int n, vector<vector<int>>& edges) {
        // all-pairs distances in the tree (Floyd-Warshall, n <= 15)
        vector<vector<int>> d(n, vector<int>(n, 100));
        for (int i = 0; i < n; i++) d[i][i] = 0;
        for (auto& e : edges) d[e[0] - 1][e[1] - 1] = d[e[1] - 1][e[0] - 1] = 1;
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        vector<int> ans(n - 1, 0);
        for (int mask = 1; mask < (1 << n); mask++) {
            int nodes = __builtin_popcount(mask);
            if (nodes < 2) continue;
            // a vertex subset of a tree is connected  <=>  it contains exactly nodes-1 tree edges
            int inside = 0;
            for (auto& e : edges) if ((mask >> (e[0] - 1) & 1) && (mask >> (e[1] - 1) & 1)) inside++;
            if (inside != nodes - 1) continue;
            int diam = 0;                                   // tree paths stay inside a connected subtree
            for (int i = 0; i < n; i++) if (mask >> i & 1)
                for (int j = i + 1; j < n; j++) if (mask >> j & 1) diam = max(diam, d[i][j]);
            ans[diam - 1]++;
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(int n, vector<vector<int>>& edges) {   // BFS inside each subset
    vector<vector<int>> g(n); for (auto& e : edges) { g[e[0] - 1].push_back(e[1] - 1); g[e[1] - 1].push_back(e[0] - 1); }
    vector<int> ans(n - 1, 0);
    for (int mask = 1; mask < (1 << n); mask++) {
        if (__builtin_popcount(mask) < 2) continue;
        int diam = 0; bool conn = true;
        for (int s = 0; s < n && conn; s++) if (mask >> s & 1) {
            vector<int> dist(n, -1); queue<int> q; q.push(s); dist[s] = 0;
            while (!q.empty()) { int u = q.front(); q.pop(); for (int v : g[u]) if ((mask >> v & 1) && dist[v] < 0) { dist[v] = dist[u] + 1; q.push(v); } }
            for (int v = 0; v < n; v++) if (mask >> v & 1) { if (dist[v] < 0) conn = false; diam = max(diam, dist[v]); }
        }
        if (conn) ans[diam - 1]++;
    }
    return ans;
}
int main() {
    bool ok = true;
    vector<vector<int>> e1 = {{1,2},{2,3},{2,4}}, e2 = {{1,2}}, e3 = {{1,2},{2,3}};
    if (Solution().countSubgraphsForEachDiameter(4, e1) != vector<int>{3,4,0}) { ok = false; cout << "FAIL 1617 ex1\n"; }
    if (Solution().countSubgraphsForEachDiameter(2, e2) != vector<int>{1}) { ok = false; cout << "FAIL 1617 ex2\n"; }
    if (Solution().countSubgraphsForEachDiameter(3, e3) != vector<int>{2,1}) { ok = false; cout << "FAIL 1617 ex3\n"; }
    mt19937 rng(1617);
    for (int it = 0; it < 200 && ok; it++) {
        int n = rng() % 9 + 2; vector<vector<int>> e; vector<int> lab(n); iota(lab.begin(), lab.end(), 1); shuffle(lab.begin(), lab.end(), rng);
        for (int v = 1; v < n; v++) e.push_back({lab[v], lab[rng() % v]});
        if (Solution().countSubgraphsForEachDiameter(n, e) != brute(n, e)) { ok = false; cout << "FAIL 1617 brute\n"; }
    }
    if (ok) cout << "OK 1617\n";
}
