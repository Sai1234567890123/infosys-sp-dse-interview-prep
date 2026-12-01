// LC 2925 Maximum Score After Applying Operations on a Tree
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumScoreAfterOperations(vector<vector<int>>& edges, vector<int>& values) {
        int n = values.size();
        vector<vector<int>> adj(n);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        // keep(u) = minimum total value we must leave untaken in u's subtree so that
        // every root-to-leaf path through u keeps at least one node (values are positive).
        // Iterative DFS order to avoid deep recursion on a path-shaped tree.
        vector<int> parent(n, -1), order; order.reserve(n);
        vector<int> st = {0}; parent[0] = 0;
        while (!st.empty()) {
            int u = st.back(); st.pop_back(); order.push_back(u);
            for (int v : adj[u]) if (parent[v] == -1) { parent[v] = u; st.push_back(v); }
        }
        vector<long long> keep(n, 0), childSum(n, 0);
        vector<bool> hasChild(n, false);
        for (int i = n - 1; i >= 0; i--) {    // children are processed before parents
            int u = order[i];
            // leaf: must keep itself; otherwise keep u alone, or let every child subtree handle it
            keep[u] = hasChild[u] ? min<long long>(values[u], childSum[u]) : values[u];
            if (u != 0) { childSum[parent[u]] += keep[u]; hasChild[parent[u]] = true; }
        }
        long long total = accumulate(values.begin(), values.end(), 0LL);
        return total - keep[0];               // take everything except the minimum we must keep
    }
};
// ---- tests ----
long long brute(const vector<vector<int>>& edges, const vector<int>& val) { // try all kept subsets
    int n = val.size(); vector<vector<int>> adj(n); for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
    long long best = 0;
    for (int mask = 0; mask < (1 << n); mask++) { // mask = taken nodes
        bool healthy = true;
        function<void(int,int,long long)> go = [&](int u, int p, long long s) {
            if (!(mask >> u & 1)) s += val[u];
            bool leaf = true;
            for (int v : adj[u]) if (v != p) { leaf = false; go(v, u, s); }
            if (leaf && s == 0) healthy = false; };
        go(0, -1, 0);
        if (healthy) { long long sc = 0; for (int i = 0; i < n; i++) if (mask >> i & 1) sc += val[i]; best = max(best, sc); }
    }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> e1 = {{0,1},{0,2},{0,3},{2,4},{4,5}}, e2 = {{0,1},{0,2},{1,3},{1,4},{2,5},{2,6}};
    vector<int> v1 = {5,2,5,2,1,1}, v2 = {20,10,9,7,4,3,5};
    if (Solution().maximumScoreAfterOperations(e1, v1) != 11) { ok = false; cout << "FAIL 2925 ex1\n"; }
    if (Solution().maximumScoreAfterOperations(e2, v2) != 40) { ok = false; cout << "FAIL 2925 ex2\n"; }
    mt19937 rng(25);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 9 + 2; vector<vector<int>> e; for (int i = 1; i < n; i++) e.push_back({int(rng() % i), i});
        vector<int> v(n); for (auto& x : v) x = rng() % 10 + 1;
        if (Solution().maximumScoreAfterOperations(e, v) != brute(e, v)) { ok = false; cout << "FAIL 2925 brute\n"; break; }
    }
    if (ok) cout << "OK 2925\n";
}
