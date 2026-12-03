// LC 2538 Difference Between Maximum and Minimum Price Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxOutput(int n, vector<vector<int>>& edges, vector<int>& price) {
        // Prices are positive, so for a root r the min path is just [r] and the max path goes down to a leaf.
        // cost(r) = (best downward path from r) - price[r]: a path with one end removed.
        vector<vector<int>> g(n);
        for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
        // iterative post-order (avoids deep recursion on a chain of 10^5 nodes)
        vector<int> order, par(n, -1), st = {0};
        par[0] = n;                                    // sentinel "parent" for the root
        while (!st.empty()) {
            int u = st.back(); st.pop_back(); order.push_back(u);
            for (int v : g[u]) if (par[v] == -1) { par[v] = u; st.push_back(v); }
        }
        // full[u]  = max sum of a downward path from u that ends at a leaf (leaf counted)
        // trim[u]  = same path but without the end node's price
        vector<long long> full(n), trim(n);
        long long ans = 0;
        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];
            long long a = price[u], b = 0;              // u alone: full = price[u], trimmed = 0
            for (int v : g[u]) {
                if (v == par[u]) continue;
                // join the best chain seen so far with the chain through v; exactly one end is trimmed
                ans = max({ans, a + trim[v], b + full[v]});
                a = max(a, full[v] + price[u]);
                b = max(b, trim[v] + price[u]);
            }
            full[u] = a; trim[u] = b;
        }
        return ans;
    }
};
// ---- tests ----
long long brute(int n, vector<vector<int>>& edges, vector<int>& price) {
    vector<vector<int>> g(n);
    for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
    long long ans = 0;
    for (int r = 0; r < n; r++) {
        long long mx = 0;
        function<void(int, int, long long)> dfs = [&](int u, int p, long long s) {
            s += price[u]; mx = max(mx, s);
            for (int v : g[u]) if (v != p) dfs(v, u, s);
        };
        dfs(r, -1, 0);
        ans = max(ans, mx - price[r]);
    }
    return ans;
}
int main() {
    bool ok = true;
    {
        vector<vector<int>> e = {{0,1},{1,2},{1,3},{3,4},{3,5}}; vector<int> p = {9,8,7,6,10,5};
        if (Solution().maxOutput(6, e, p) != 24) { ok = false; cout << "FAIL 2538 ex1\n"; }
    }
    {
        vector<vector<int>> e = {{0,1},{1,2}}; vector<int> p = {1,1,1};
        if (Solution().maxOutput(3, e, p) != 2) { ok = false; cout << "FAIL 2538 ex2\n"; }
    }
    mt19937 rng(5);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 10 + 1; vector<vector<int>> e; vector<int> p(n);
        for (int i = 1; i < n; i++) { int q = rng() % i; if (rng() % 2) e.push_back({q, i}); else e.push_back({i, q}); }
        for (auto& x : p) x = rng() % 20 + 1;
        if (Solution().maxOutput(n, e, p) != brute(n, e, p)) { ok = false; cout << "FAIL 2538 brute\n"; }
    }
    if (ok) cout << "OK 2538\n";
}
