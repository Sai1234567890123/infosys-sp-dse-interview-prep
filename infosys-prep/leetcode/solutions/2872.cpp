// LC 2872 Maximum Number of K-Divisible Components
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxKDivisibleComponents(int n, vector<vector<int>>& edges, vector<int>& values, int k) {
        vector<vector<int>> g(n);
        for (auto &e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
        // iterative DFS order from root 0, then process children before parents
        vector<int> order, parent(n, -1);
        order.reserve(n);
        vector<int> st{0}; parent[0] = 0;
        while (!st.empty()) {
            int u = st.back(); st.pop_back(); order.push_back(u);
            for (int v : g[u]) if (parent[v] == -1) { parent[v] = u; st.push_back(v); }
        }
        vector<long long> rem(n);                       // subtree sum mod k
        int comps = 0;
        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];
            rem[u] = (rem[u] + values[u]) % k;
            if (rem[u] == 0) comps++;                   // cut the edge above u: this subtree is its own component
            else if (u != 0) rem[parent[u]] += rem[u];  // otherwise it must stay attached to its parent
        }
        return comps;
    }
};
// ---- tests ----
int brute(int n, const vector<vector<int>>& edges, const vector<int>& val, int k) {
    int m = edges.size(), best = 0;
    for (int mask = 0; mask < (1 << m); mask++) {           // mask = removed edges
        vector<int> p(n); iota(p.begin(), p.end(), 0);
        function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
        for (int i = 0; i < m; i++) if (!(mask >> i & 1)) p[f(edges[i][0])] = f(edges[i][1]);
        map<int, long long> s; for (int i = 0; i < n; i++) s[f(i)] += val[i];
        bool good = true; for (auto &q : s) if (q.second % k) good = false;
        if (good) best = max(best, (int)s.size());
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{0,2},{1,2},{1,3},{2,4}}; vector<int> v{1,8,1,4,4}; ok &= Solution().maxKDivisibleComponents(5, e, v, 6) == 2; }
    { vector<vector<int>> e{{0,1},{0,2},{1,3},{1,4},{2,5},{2,6}}; vector<int> v{3,0,6,1,5,2,1}; ok &= Solution().maxKDivisibleComponents(7, e, v, 3) == 3; }
    if (!ok) cout << "FAIL 2872 example\n";
    mt19937 rng(17);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 9, k = 1 + rng() % 5; vector<vector<int>> e; vector<int> v(n);
        for (int i = 1; i < n; i++) e.push_back({(int)(rng() % i), i});
        long long s = 0; for (auto &x : v) { x = rng() % 10; s += x; }
        v[rng() % n] += (k - s % k) % k;                    // make the total divisible by k
        if (Solution().maxKDivisibleComponents(n, e, v, k) != brute(n, e, v, k)) { ok = false; cout << "FAIL 2872 brute\n"; }
    }
    if (ok) cout << "OK 2872\n";
}
