// LC 1584 Min Cost to Connect All Points
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = points.size();
        vector<int> best(n, INT_MAX);      // cheapest edge from the tree to each outside point
        vector<bool> inTree(n, false);
        best[0] = 0;
        int total = 0;
        for (int it = 0; it < n; it++) {   // dense Prim: O(n^2), no edge list needed
            int u = -1;
            for (int v = 0; v < n; v++)
                if (!inTree[v] && (u < 0 || best[v] < best[u])) u = v;
            inTree[u] = true; total += best[u];
            for (int v = 0; v < n; v++) if (!inTree[v]) {
                int d = abs(points[u][0] - points[v][0]) + abs(points[u][1] - points[v][1]);
                best[v] = min(best[v], d);     // relax using the newly added point
            }
        }
        return total;
    }
};
// ---- tests ----
int kruskal(vector<vector<int>>& p) {
    int n = p.size(); vector<array<int,3>> e;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) e.push_back({abs(p[i][0]-p[j][0]) + abs(p[i][1]-p[j][1]), i, j});
    sort(e.begin(), e.end()); vector<int> par(n); iota(par.begin(), par.end(), 0);
    function<int(int)> f = [&](int x) { return par[x] == x ? x : par[x] = f(par[x]); };
    int s = 0; for (auto& [w, a, b] : e) { int x = f(a), y = f(b); if (x != y) { par[x] = y; s += w; } }
    return s;
}
int main() {
    bool ok = true;
    { vector<vector<int>> p{{0,0},{2,2},{3,10},{5,2},{7,0}}; ok &= Solution().minCostConnectPoints(p) == 20; }
    { vector<vector<int>> p{{3,12},{-2,5},{-4,1}}; ok &= Solution().minCostConnectPoints(p) == 18; }
    mt19937 rng(5);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 9; set<pair<int,int>> s; vector<vector<int>> p;
        while ((int)p.size() < n) { int x = rng() % 21 - 10, y = rng() % 21 - 10; if (s.insert({x, y}).second) p.push_back({x, y}); }
        if (Solution().minCostConnectPoints(p) != kruskal(p)) ok = false;
    }
    cout << (ok ? "OK 1584" : "FAIL 1584") << "\n";
}
