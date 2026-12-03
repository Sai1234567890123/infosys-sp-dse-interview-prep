// LC 3553 Minimum Weighted Subgraph With the Required Paths II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> minimumWeight(vector<vector<int>>& edges, vector<vector<int>>& queries) {
        int n = edges.size() + 1, LOG = 1;
        while ((1 << LOG) < n) LOG++;
        vector<vector<pair<int,int>>> g(n);
        for (auto& e : edges) { g[e[0]].push_back({e[1], e[2]}); g[e[1]].push_back({e[0], e[2]}); }
        vector<int> depth(n, 0);
        vector<long long> dist(n, 0);                       // weighted distance from root 0
        vector<vector<int>> up(LOG, vector<int>(n, 0));     // up[j][v] = 2^j-th ancestor of v
        vector<int> st{0}; vector<char> seen(n, 0); seen[0] = 1;
        while (!st.empty()) {                               // iterative DFS (tree can be a long path)
            int u = st.back(); st.pop_back();
            for (auto [v, w] : g[u]) if (!seen[v]) {
                seen[v] = 1; up[0][v] = u; depth[v] = depth[u] + 1; dist[v] = dist[u] + w;
                st.push_back(v);
            }
        }
        for (int j = 1; j < LOG; j++)
            for (int v = 0; v < n; v++) up[j][v] = up[j - 1][up[j - 1][v]];
        auto lca = [&](int a, int b) {
            if (depth[a] < depth[b]) swap(a, b);
            for (int j = LOG - 1; j >= 0; j--) if (depth[a] - (1 << j) >= depth[b]) a = up[j][a];
            if (a == b) return a;
            for (int j = LOG - 1; j >= 0; j--) if (up[j][a] != up[j][b]) { a = up[j][a]; b = up[j][b]; }
            return up[0][a];
        };
        auto d = [&](int a, int b) { return dist[a] + dist[b] - 2 * dist[lca(a, b)]; };
        vector<int> ans;
        for (auto& q : queries) {
            // the smallest subtree joining 3 nodes uses each of its edges in exactly two of the three pairwise paths
            long long s = d(q[0], q[1]) + d(q[1], q[2]) + d(q[0], q[2]);
            ans.push_back((int)(s / 2));
        }
        return ans;
    }
};
// ---- tests ----
// brute: union of the edges on path(src1, dest) and path(src2, dest)
vector<int> brute(vector<vector<int>>& edges, vector<vector<int>>& queries) {
    int n = edges.size() + 1; vector<vector<array<int,3>>> g(n);
    for (int i = 0; i < (int)edges.size(); i++) { auto& e = edges[i]; g[e[0]].push_back({e[1], e[2], i}); g[e[1]].push_back({e[0], e[2], i}); }
    vector<int> res;
    for (auto& q : queries) {
        int dest = q[2]; vector<int> pe(n, -1), pv(n, -1); vector<char> vis(n, 0);
        queue<int> bq; bq.push(dest); vis[dest] = 1;
        while (!bq.empty()) { int u = bq.front(); bq.pop(); for (auto [v, w, id] : g[u]) if (!vis[v]) { vis[v] = 1; pv[v] = u; pe[v] = id; bq.push(v); } }
        set<int> used;
        for (int s : {q[0], q[1]}) for (int c = s; c != dest; c = pv[c]) used.insert(pe[c]);
        int tot = 0; for (int id : used) tot += edges[id][2];
        res.push_back(tot);
    }
    return res;
}
int main() {
    bool ok = true;
    auto check = [&](vector<vector<int>> e, vector<vector<int>> q, vector<int> exp, const char* name) {
        if (Solution().minimumWeight(e, q) != exp) { ok = false; cout << name << " failed\n"; }
    };
    check({{0,1,2},{1,2,3},{1,3,5},{1,4,4},{2,5,6}}, {{2,3,4},{0,2,5}}, {12,11}, "ex1");
    check({{1,0,8},{0,2,7}}, {{0,1,2}}, {15}, "ex2");
    mt19937 rng(3553);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 3 + rng() % 9; vector<int> lab(n); iota(lab.begin(), lab.end(), 0); shuffle(lab.begin(), lab.end(), rng);
        vector<vector<int>> e; for (int i = 1; i < n; i++) e.push_back({lab[i], lab[rng() % i], 1 + (int)(rng() % 10)});
        vector<vector<int>> q;
        for (int k = 0; k < 5; k++) { vector<int> v(n); iota(v.begin(), v.end(), 0); shuffle(v.begin(), v.end(), rng); q.push_back({v[0], v[1], v[2]}); }
        check(e, q, brute(e, q), "brute");
    }
    {   // long path: deep tree must not overflow the stack
        int n = 100000; vector<vector<int>> e; for (int i = 1; i < n; i++) e.push_back({i - 1, i, 10000});
        check(e, {{0, n - 1, n / 2}}, {10000 * (n - 1)}, "path");
    }
    cout << (ok ? "OK 3553" : "FAIL 3553") << "\n";
}
