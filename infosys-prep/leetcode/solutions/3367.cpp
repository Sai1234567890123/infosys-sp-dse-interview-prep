// LC 3367 Maximize Sum of Weights after Edge Removals
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximizeSumOfWeights(vector<vector<int>>& edges, int k) {
        int n = edges.size() + 1;
        vector<vector<pair<int,int>>> g(n);
        for (auto& e : edges) { g[e[0]].push_back({e[1], e[2]}); g[e[1]].push_back({e[0], e[2]}); }
        vector<int> order, par(n, -1), pw(n, 0);
        vector<int> st = {0}; vector<bool> seen(n, false); seen[0] = true;
        while (!st.empty()) { int v = st.back(); st.pop_back(); order.push_back(v);
            for (auto [u, w] : g[v]) if (!seen[u]) { seen[u] = true; par[u] = v; pw[u] = w; st.push_back(u); } }
        // keep[v] = best in subtree if v may keep k-1 child edges (edge to parent is kept)
        // full[v] = best in subtree if v may keep k child edges (edge to parent removed)
        vector<long long> keep(n), full(n);
        for (int i = n - 1; i >= 0; i--) {
            int v = order[i];
            long long base = 0; vector<long long> gains;
            for (auto [u, w] : g[v]) if (u != par[v]) {
                base += full[u];                                 // default: cut edge v-u
                long long gain = w + keep[u] - full[u];          // extra if we keep edge v-u
                if (gain > 0) gains.push_back(gain);
            }
            sort(gains.rbegin(), gains.rend());
            long long sFull = 0, sKeep = 0;
            for (int j = 0; j < (int)gains.size() && j < k; j++) {
                sFull += gains[j];                               // up to k kept child edges
                if (j < k - 1) sKeep += gains[j];                // only k-1 if the parent edge is kept
            }
            keep[v] = base + sKeep;
            full[v] = base + sFull;
        }
        return full[0];
    }
};
// ---- tests ----
long long brute(int n, vector<vector<int>>& e, int k) {
    int m = e.size(); long long best = 0;
    for (int mask = 0; mask < (1 << m); mask++) {
        vector<int> deg(n, 0); long long s = 0;
        for (int i = 0; i < m; i++) if (mask >> i & 1) { deg[e[i][0]]++; deg[e[i][1]]++; s += e[i][2]; }
        if (*max_element(deg.begin(), deg.end()) <= k) best = max(best, s);
    }
    return best;
}
int main() {
    bool ok = true; Solution s;
    vector<vector<int>> a = {{0,1,4},{0,2,2},{2,3,12},{2,4,6}}; ok &= s.maximizeSumOfWeights(a, 2) == 22;
    vector<vector<int>> b = {{0,1,5},{1,2,10},{0,3,15},{3,4,20},{3,5,5},{0,6,10}}; ok &= s.maximizeSumOfWeights(b, 3) == 65;
    mt19937 rng(12);
    for (int it = 0; it < 400; it++) {
        int n = rng() % 10 + 2, k = rng() % (n - 1) + 1; vector<vector<int>> e;
        for (int i = 1; i < n; i++) e.push_back({(int)(rng() % i), i, (int)(rng() % 20 + 1)});
        if (s.maximizeSumOfWeights(e, k) != brute(n, e, k)) ok = false;
    }
    cout << (ok ? "OK 3367" : "FAIL 3367") << endl;
}
