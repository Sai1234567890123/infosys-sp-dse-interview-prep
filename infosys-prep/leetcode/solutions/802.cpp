// LC 802 Find Eventual Safe States
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<vector<int>> rev(n);              // reversed edges: v -> u for every u -> v
        vector<int> outdeg(n);
        for (int u = 0; u < n; u++) {
            outdeg[u] = graph[u].size();
            for (int v : graph[u]) rev[v].push_back(u);
        }
        queue<int> q;
        for (int u = 0; u < n; u++) if (outdeg[u] == 0) q.push(u);  // terminal nodes are safe
        vector<bool> safe(n, false);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            safe[v] = true;
            for (int u : rev[v])
                if (--outdeg[u] == 0) q.push(u);  // all of u's edges lead to safe nodes -> u is safe
        }
        vector<int> res;
        for (int u = 0; u < n; u++) if (safe[u]) res.push_back(u);  // already in ascending order
        return res;
    }
};
// ---- tests ----
vector<int> brute(const vector<vector<int>>& g) {
    int n = g.size();
    vector<vector<bool>> reach(n, vector<bool>(n, false));   // reach[u][v]: path of length >= 1
    for (int u = 0; u < n; u++) for (int v : g[u]) reach[u][v] = true;
    for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) if (reach[i][k]) for (int j = 0; j < n; j++) if (reach[k][j]) reach[i][j] = true;
    vector<int> res;
    for (int u = 0; u < n; u++) {
        bool bad = reach[u][u];
        for (int v = 0; v < n; v++) if (reach[u][v] && reach[v][v]) bad = true;   // can reach a cycle
        if (!bad) res.push_back(u);
    }
    return res;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> g, vector<int> exp) {
        vector<int> got = Solution().eventualSafeNodes(g);
        if (got != exp) { ok = false; cout << "FAIL 802\n"; }
    };
    chk({{1,2},{2,3},{5},{0},{5},{},{}}, {2,4,5,6});
    chk({{1,2,3,4},{1,2},{3,4},{0,4},{}}, {4});
    mt19937 rng(71);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 7; vector<vector<int>> g(n);
        for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) if (rng() % 4 == 0) g[u].push_back(v);
        chk(g, brute(g));
    }
    cout << (ok ? "OK 802" : "FAIL 802") << "\n";
}
