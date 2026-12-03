// LC 2646 Minimize the Total Price of the Trips
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<vector<int>> adj;
    vector<int> freq;
    // add 1 to every node on the path u -> target; returns true if target is below u
    bool mark(int u, int parent, int target) {
        if (u == target) { freq[u]++; return true; }
        for (int v : adj[u])
            if (v != parent && mark(v, u, target)) { freq[u]++; return true; }
        return false;
    }
    // returns {cost if u keeps full price, cost if u is halved} for u's subtree
    pair<int,int> dfs(int u, int parent, vector<int>& price) {
        int full = price[u] * freq[u], half = price[u] / 2 * freq[u];
        for (int v : adj[u]) {
            if (v == parent) continue;
            auto [vf, vh] = dfs(v, u, price);
            full += min(vf, vh);   // u full: child may be either
            half += vf;            // u halved: child must stay full (no two adjacent halved)
        }
        return {full, half};
    }
public:
    int minimumTotalPrice(int n, vector<vector<int>>& edges, vector<int>& price, vector<vector<int>>& trips) {
        adj.assign(n, {});
        freq.assign(n, 0);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        for (auto& t : trips) mark(t[0], -1, t[1]);     // the tree path is unique
        auto [f, h] = dfs(0, -1, price);
        return min(f, h);
    }
};
// ---- tests ----
int brute(int n, vector<vector<int>>& e, vector<int>& price, vector<vector<int>>& trips) {
    vector<vector<int>> adj(n); for (auto& x : e) { adj[x[0]].push_back(x[1]); adj[x[1]].push_back(x[0]); }
    vector<int> fr(n, 0);
    for (auto& t : trips) {            // BFS parents from start, then walk back from end
        vector<int> par(n, -2); queue<int> q; q.push(t[0]); par[t[0]] = -1;
        while (!q.empty()) { int u = q.front(); q.pop(); for (int v : adj[u]) if (par[v] == -2) { par[v] = u; q.push(v); } }
        for (int v = t[1]; v != -1; v = par[v]) fr[v]++;
    }
    int best = INT_MAX;
    for (int mask = 0; mask < (1 << n); mask++) {
        bool okm = true; for (auto& x : e) if ((mask >> x[0] & 1) && (mask >> x[1] & 1)) okm = false;
        if (!okm) continue;
        int c = 0; for (int i = 0; i < n; i++) c += fr[i] * ((mask >> i & 1) ? price[i] / 2 : price[i]);
        best = min(best, c);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{0,1},{1,2},{1,3}}, t{{0,3},{2,1},{2,3}}; vector<int> p{2,2,10,6}; ok &= Solution().minimumTotalPrice(4, e, p, t) == 23; }
    { vector<vector<int>> e{{0,1}}, t{{0,0}}; vector<int> p{2,2}; ok &= Solution().minimumTotalPrice(2, e, p, t) == 1; }
    if (!ok) { cout << "FAIL 2646 examples\n"; return 0; }
    mt19937 rng(83);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 10; vector<vector<int>> e; for (int i = 1; i < n; i++) e.push_back({(int)(rng() % i), i});
        vector<int> p(n); for (auto& x : p) x = 2 * (1 + rng() % 20);
        int m = 1 + rng() % 6; vector<vector<int>> t(m); for (auto& x : t) x = {(int)(rng() % n), (int)(rng() % n)};
        if (Solution().minimumTotalPrice(n, e, p, t) != brute(n, e, p, t)) { cout << "FAIL 2646 brute\n"; return 0; }
    }
    cout << "OK 2646\n";
}
