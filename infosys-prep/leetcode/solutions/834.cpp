// LC 834 Sum of Distances in Tree
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> sumOfDistancesInTree(int n, vector<vector<int>>& edges) {
        vector<vector<int>> g(n);
        for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
        // iterative DFS order from root 0 (avoids deep recursion on a path of 3*10^4 nodes)
        vector<int> order, par(n, -1), st = {0};
        vector<bool> seen(n, false); seen[0] = true;
        while (!st.empty()) {
            int u = st.back(); st.pop_back(); order.push_back(u);
            for (int v : g[u]) if (!seen[v]) { seen[v] = true; par[v] = u; st.push_back(v); }
        }
        vector<long long> cnt(n, 1), ans(n, 0);
        // pass 1 (children before parents): subtree sizes and sum of distances from 0
        for (int i = n - 1; i > 0; i--) {
            int u = order[i];
            cnt[par[u]] += cnt[u];
            ans[par[u]] += ans[u] + cnt[u];      // every node in u's subtree is one step further from par
        }
        // pass 2 (parents before children): re-root from parent p to child u
        // cnt[u] nodes get 1 closer, n - cnt[u] nodes get 1 further
        for (int i = 1; i < n; i++) {
            int u = order[i];
            ans[u] = ans[par[u]] - cnt[u] + (n - cnt[u]);
        }
        return vector<int>(ans.begin(), ans.end());
    }
};
// ---- tests ----
vector<int> brute(int n, vector<vector<int>>& edges) {
    vector<vector<int>> g(n); for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
    vector<int> r(n);
    for (int s = 0; s < n; s++) { vector<int> d(n, -1); queue<int> q; q.push(s); d[s] = 0;
        while (!q.empty()) { int u = q.front(); q.pop(); for (int v : g[u]) if (d[v] < 0) { d[v] = d[u] + 1; q.push(v); } }
        r[s] = accumulate(d.begin(), d.end(), 0); }
    return r;
}
int main() {
    bool ok = true;
    vector<vector<int>> e1 = {{0,1},{0,2},{2,3},{2,4},{2,5}}, e2 = {}, e3 = {{1,0}};
    if (Solution().sumOfDistancesInTree(6, e1) != vector<int>{8,12,6,10,10,10}) { ok = false; cout << "FAIL 834 ex1\n"; }
    if (Solution().sumOfDistancesInTree(1, e2) != vector<int>{0}) { ok = false; cout << "FAIL 834 ex2\n"; }
    if (Solution().sumOfDistancesInTree(2, e3) != vector<int>{1,1}) { ok = false; cout << "FAIL 834 ex3\n"; }
    mt19937 rng(23);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 12 + 1; vector<vector<int>> e;
        for (int i = 1; i < n; i++) e.push_back({i, (int)(rng() % i)});
        vector<int> perm(n); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin(), perm.end(), rng);
        for (auto& x : e) { x[0] = perm[x[0]]; x[1] = perm[x[1]]; }
        if (Solution().sumOfDistancesInTree(n, e) != brute(n, e)) { ok = false; cout << "FAIL 834 brute\n"; }
    }
    if (ok) cout << "OK 834\n";
}
