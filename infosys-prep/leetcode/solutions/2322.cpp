// LC 2322 Minimum Score After Removals on a Tree
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumScore(vector<int>& nums, vector<vector<int>>& edges) {
        int n = nums.size();
        vector<vector<int>> adj(n);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        // root at 0: sub[v] = XOR of v's subtree, tin/tout = DFS entry/exit times for ancestor tests
        vector<int> sub(nums.begin(), nums.end()), tin(n), tout(n), par(n, -1);
        int timer = 0;
        function<void(int)> dfs = [&](int u) {
            tin[u] = timer++;
            for (int v : adj[u]) if (v != par[u]) { par[v] = u; dfs(v); sub[u] ^= sub[v]; }
            tout[u] = timer;
        };
        dfs(0);
        auto isAnc = [&](int a, int b) { return tin[a] <= tin[b] && tout[b] <= tout[a]; };   // a above b
        int total = sub[0], best = INT_MAX;
        // removing the edge above node u cuts off u's subtree; try every pair of such nodes
        for (int u = 1; u < n; u++)
            for (int v = u + 1; v < n; v++) {
                int a, b, c;
                if (isAnc(u, v))      { a = sub[v]; b = sub[u] ^ sub[v]; c = total ^ sub[u]; }   // v inside u
                else if (isAnc(v, u)) { a = sub[u]; b = sub[v] ^ sub[u]; c = total ^ sub[v]; }   // u inside v
                else                  { a = sub[u]; b = sub[v]; c = total ^ sub[u] ^ sub[v]; }   // separate
                best = min(best, max({a, b, c}) - min({a, b, c}));
            }
        return best;
    }
};
// ---- tests ----
int brute(vector<int> nums, vector<vector<int>> edges) {
    int n = nums.size(), E = edges.size(), best = INT_MAX;
    for (int x = 0; x < E; x++) for (int y = x + 1; y < E; y++) {
        vector<int> p(n); iota(p.begin(), p.end(), 0);
        function<int(int)> f = [&](int a) { return p[a] == a ? a : p[a] = f(p[a]); };
        for (int i = 0; i < E; i++) if (i != x && i != y) p[f(edges[i][0])] = f(edges[i][1]);
        map<int, int> xr; for (int v = 0; v < n; v++) xr[f(v)] ^= nums[v];
        int mx = INT_MIN, mn = INT_MAX; for (auto& [r, val] : xr) { mx = max(mx, val); mn = min(mn, val); }
        best = min(best, mx - mn);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,5,5,4,11}; vector<vector<int>> e{{0,1},{1,2},{1,3},{3,4}}; ok &= Solution().minimumScore(a, e) == 9; }
    { vector<int> a{5,5,2,4,4,2}; vector<vector<int>> e{{0,1},{1,2},{5,2},{4,3},{1,3}}; ok &= Solution().minimumScore(a, e) == 0; }
    mt19937 rng(22);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 3 + rng() % 8; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 30;
        vector<vector<int>> e; for (int v = 1; v < n; v++) e.push_back({(int)(rng() % v), v});
        vector<int> perm(n); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin(), perm.end(), rng);
        for (auto& x : e) { x[0] = perm[x[0]]; x[1] = perm[x[1]]; }
        if (Solution().minimumScore(a, e) != brute(a, e)) ok = false;
    }
    cout << (ok ? "OK 2322" : "FAIL 2322") << "\n";
}
