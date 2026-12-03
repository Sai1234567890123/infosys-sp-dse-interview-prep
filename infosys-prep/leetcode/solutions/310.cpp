// LC 310 Minimum Height Trees
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
        if (n == 1) return {0};
        vector<vector<int>> adj(n);
        vector<int> deg(n, 0);
        for (auto& e : edges) {
            adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]);
            deg[e[0]]++; deg[e[1]]++;
        }
        vector<int> leaves;
        for (int i = 0; i < n; i++) if (deg[i] == 1) leaves.push_back(i);
        int remaining = n;
        while (remaining > 2) {                    // peel leaves layer by layer toward the center
            remaining -= leaves.size();
            vector<int> next;
            for (int u : leaves)
                for (int v : adj[u])
                    if (--deg[v] == 1) next.push_back(v);
            leaves = next;
        }
        return leaves;                             // 1 or 2 centers remain
    }
};
// ---- tests ----
vector<int> brute(int n, const vector<vector<int>>& edges) {
    vector<vector<int>> adj(n); for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
    vector<int> h(n);
    for (int s = 0; s < n; s++) { vector<int> d(n, -1); queue<int> q; q.push(s); d[s] = 0; int mx = 0;
        while (!q.empty()) { int u = q.front(); q.pop(); mx = max(mx, d[u]); for (int v : adj[u]) if (d[v] < 0) { d[v] = d[u] + 1; q.push(v); } }
        h[s] = mx; }
    int mn = *min_element(h.begin(), h.end()); vector<int> r; for (int i = 0; i < n; i++) if (h[i] == mn) r.push_back(i);
    return r;
}
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> a = {{1,0},{1,2},{1,3}}, b = {{3,0},{3,1},{3,2},{3,4},{5,4}};
    ok &= sol.findMinHeightTrees(4, a) == vector<int>({1});
    auto rb = sol.findMinHeightTrees(6, b); sort(rb.begin(), rb.end());
    ok &= rb == vector<int>({3,4});
    mt19937 rng(89);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 10 + 1; vector<vector<int>> e;
        for (int i = 1; i < n; i++) e.push_back({int(rng() % i), i});
        auto r = sol.findMinHeightTrees(n, e); sort(r.begin(), r.end());
        if (r != brute(n, e)) ok = false;
    }
    puts(ok ? "OK 310" : "FAIL 310");
}
