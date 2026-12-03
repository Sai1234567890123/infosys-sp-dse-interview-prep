// LC 3543 Maximum Weighted K-Edge Path
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxWeight(int n, vector<vector<int>>& edges, int k, int t) {
        // cur[v] bit s = some path with j edges ends at v with weight s (only s < t kept)
        vector<bitset<600>> cur(n), nxt(n);
        for (int v = 0; v < n; v++) cur[v][0] = 1;      // 0 edges: weight 0 at every node
        bitset<600> mask;
        for (int s = 0; s < t; s++) mask[s] = 1;      // keep sums strictly below t
        for (int j = 0; j < k; j++) {
            for (auto& b : nxt) b.reset();
            for (auto& e : edges) nxt[e[1]] |= (cur[e[0]] << e[2]) & mask;
            swap(cur, nxt);
        }
        int best = -1;
        for (int v = 0; v < n; v++)
            for (int s = t - 1; s > best; s--) if (cur[v][s]) { best = s; break; }
        return best;
    }
};
// ---- tests ----
int brute(int n, vector<vector<int>>& edges, int k, int t) {   // DFS over all k-edge paths
    vector<vector<pair<int,int>>> g(n); for (auto& e : edges) g[e[0]].push_back({e[1], e[2]});
    int best = -1;
    function<void(int,int,int)> dfs = [&](int v, int d, int w) {
        if (d == k) { if (w < t) best = max(best, w); return; }
        for (auto [u, c] : g[v]) dfs(u, d + 1, w + c);
    };
    for (int v = 0; v < n; v++) dfs(v, 0, 0);
    return best;
}
int main() {
    bool ok = true; Solution s;
    vector<vector<int>> a = {{0,1,1},{1,2,2}}; ok &= s.maxWeight(3, a, 2, 4) == 3;
    vector<vector<int>> b = {{0,1,2},{0,2,3}}; ok &= s.maxWeight(3, b, 1, 3) == 2;
    vector<vector<int>> c = {{0,1,6},{1,2,8}}; ok &= s.maxWeight(3, c, 1, 6) == -1;
    mt19937 rng(4);
    for (int it = 0; it < 400; it++) {
        int n = rng() % 7 + 1, k = rng() % 5, t = rng() % 40 + 1; vector<vector<int>> e;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (rng() % 2) e.push_back({i, j, (int)(rng() % 10 + 1)});
        if (s.maxWeight(n, e, k, t) != brute(n, e, k, t)) ok = false;
    }
    cout << (ok ? "OK 3543" : "FAIL 3543") << endl;
}
