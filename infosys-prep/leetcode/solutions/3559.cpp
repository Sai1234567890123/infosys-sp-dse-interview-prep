// LC 3559 Number of Ways to Assign Edge Weights II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> assignEdgeWeights(vector<vector<int>>& edges, vector<vector<int>>& queries) {
        const long long MOD = 1e9 + 7;
        int n = edges.size() + 1, LOG = 1;
        while ((1 << LOG) < n) LOG++;
        vector<vector<int>> g(n + 1);
        for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
        // BFS from root 1 for depth and parent, then binary lifting for LCA
        vector<int> depth(n + 1, 0);
        vector<vector<int>> up(LOG + 1, vector<int>(n + 1, 1));
        vector<char> seen(n + 1, 0);
        queue<int> q; q.push(1); seen[1] = 1;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : g[u]) if (!seen[v]) { seen[v] = 1; depth[v] = depth[u] + 1; up[0][v] = u; q.push(v); }
        }
        for (int k = 1; k <= LOG; k++)
            for (int v = 1; v <= n; v++) up[k][v] = up[k - 1][up[k - 1][v]];
        auto lca = [&](int a, int b) {
            if (depth[a] < depth[b]) swap(a, b);
            for (int k = LOG; k >= 0; k--) if (depth[a] - (1 << k) >= depth[b]) a = up[k][a];
            if (a == b) return a;
            for (int k = LOG; k >= 0; k--) if (up[k][a] != up[k][b]) { a = up[k][a]; b = up[k][b]; }
            return up[0][a];
        };
        vector<long long> pw(n + 1, 1);
        for (int i = 1; i <= n; i++) pw[i] = pw[i - 1] * 2 % MOD;
        vector<int> ans;
        for (auto& qu : queries) {
            int L = depth[qu[0]] + depth[qu[1]] - 2 * depth[lca(qu[0], qu[1])];   // edges on the path
            // weight 1 is odd, 2 is even: the sum is odd iff an odd number of edges get weight 1.
            // Half of the 2^L assignments do that (flip the last edge to switch parity).
            ans.push_back(L == 0 ? 0 : (int)pw[L - 1]);
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(vector<vector<int>>& edges, vector<vector<int>>& queries) {
    int n = edges.size() + 1; vector<vector<int>> g(n + 1);
    for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
    vector<int> res;
    for (auto& qu : queries) {
        vector<int> d(n + 1, -1); d[qu[0]] = 0; queue<int> q; q.push(qu[0]);
        while (!q.empty()) { int u = q.front(); q.pop(); for (int v : g[u]) if (d[v] < 0) { d[v] = d[u] + 1; q.push(v); } }
        int L = d[qu[1]], cnt = 0;
        for (int m = 0; m < (1 << L); m++) { int s = 0; for (int b = 0; b < L; b++) s += (m >> b & 1) ? 2 : 1; cnt += s % 2; }
        res.push_back(cnt);
    }
    return res;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{1,2}}, q{{1,1},{1,2}}; ok &= Solution().assignEdgeWeights(e, q) == vector<int>({0,1}); }
    { vector<vector<int>> e{{1,2},{1,3},{3,4},{3,5}}, q{{1,4},{3,4},{2,5}}; ok &= Solution().assignEdgeWeights(e, q) == vector<int>({2,1,4}); }
    mt19937 rng(47);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 10; vector<vector<int>> e, q;
        for (int v = 2; v <= n; v++) e.push_back({(int)(rng() % (v - 1)) + 1, v});
        for (auto& x : e) if (rng() % 2) swap(x[0], x[1]);
        for (int i = 0; i < 5; i++) q.push_back({(int)(rng() % n) + 1, (int)(rng() % n) + 1});
        if (Solution().assignEdgeWeights(e, q) != brute(e, q)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3559" : "FAIL 3559") << "\n";
}
