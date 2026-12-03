// LC 797 All Paths From Source to Target
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<vector<int>> res;
    vector<int> path;
    void dfs(vector<vector<int>>& g, int u) {
        path.push_back(u);
        if (u == (int)g.size() - 1) res.push_back(path);   // reached the target: record a copy
        else for (int v : g[u]) dfs(g, v);                  // DAG: no visited set needed, no cycles
        path.pop_back();                                    // backtrack
    }
public:
    vector<vector<int>> allPathsSourceTarget(vector<vector<int>>& graph) {
        res.clear(); path.clear();
        dfs(graph, 0);
        return res;
    }
};
// ---- tests ----
// brute: with edges only from smaller to larger labels, a path is an increasing set of middle nodes
vector<vector<int>> brute(vector<vector<int>>& g) {
    int n = g.size(); vector<vector<int>> r;
    set<pair<int,int>> E; for (int u = 0; u < n; u++) for (int v : g[u]) E.insert({u, v});
    for (int s = 0; s < (1 << max(0, n - 2)); s++) {
        vector<int> p{0}; for (int i = 1; i <= n - 2; i++) if (s >> (i - 1) & 1) p.push_back(i); p.push_back(n - 1);
        bool good = true; for (size_t i = 1; i < p.size(); i++) if (!E.count({p[i-1], p[i]})) good = false;
        if (good) r.push_back(p);
    }
    return r;
}
int main() {
    bool ok = true;
    auto check = [&](vector<vector<int>> g, vector<vector<int>> exp, const char* name) {
        auto r = Solution().allPathsSourceTarget(g); sort(r.begin(), r.end()); sort(exp.begin(), exp.end());
        if (r != exp) { ok = false; cout << name << " failed\n"; }
    };
    check({{1,2},{3},{3},{}}, {{0,1,3},{0,2,3}}, "ex1");
    check({{4,3,1},{3,2,4},{3},{4},{}}, {{0,4},{0,3,4},{0,1,3,4},{0,1,2,3,4},{0,1,4}}, "ex2");
    mt19937 rng(797);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 8; vector<vector<int>> g(n);
        for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) if (rng() % 2) g[u].push_back(v);
        for (auto& l : g) shuffle(l.begin(), l.end(), rng);
        check(g, brute(g), "brute");
    }
    cout << (ok ? "OK 797" : "FAIL 797") << "\n";
}
