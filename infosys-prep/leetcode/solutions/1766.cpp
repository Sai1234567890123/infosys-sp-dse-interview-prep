// LC 1766 Tree of Coprimes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> getCoprimes(vector<int>& nums, vector<vector<int>>& edges) {
        int n = nums.size();
        vector<vector<int>> g(n);
        for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
        // values are only 1..50: precompute which value pairs are coprime
        vector<vector<int>> cop(51);
        for (int a = 1; a <= 50; a++) for (int b = 1; b <= 50; b++) if (gcd(a, b) == 1) cop[a].push_back(b);
        // on the current root-to-node path, for each value keep a stack of (node, depth);
        // the top is the deepest (closest) ancestor with that value
        vector<vector<pair<int, int>>> last(51);
        vector<int> ans(n, -1), depth(n, 0), it(n, 0), parent(n, -1);
        // iterative DFS (the tree can be a 10^5-long chain)
        vector<int> st = {0};
        while (!st.empty()) {
            int u = st.back();
            if (it[u] == 0) {                          // first visit: answer u, then put it on the path
                int bestDepth = -1;
                for (int v : cop[nums[u]])
                    if (!last[v].empty() && last[v].back().second > bestDepth) {
                        bestDepth = last[v].back().second; ans[u] = last[v].back().first;
                    }
                last[nums[u]].push_back({u, depth[u]});
            }
            if (it[u] < (int)g[u].size()) {
                int v = g[u][it[u]++];
                if (v == parent[u]) continue;
                parent[v] = u; depth[v] = depth[u] + 1;
                st.push_back(v);
            } else {                                   // leaving u: remove it from the path
                last[nums[u]].pop_back();
                st.pop_back();
            }
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(vector<int>& nums, vector<vector<int>>& edges) {
    int n = nums.size(); vector<vector<int>> g(n);
    for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
    vector<int> par(n, -1), ord = {0}; vector<bool> seen(n, false); seen[0] = true;
    for (size_t i = 0; i < ord.size(); i++) for (int v : g[ord[i]]) if (!seen[v]) { seen[v] = true; par[v] = ord[i]; ord.push_back(v); }
    vector<int> r(n, -1);
    for (int u = 0; u < n; u++) for (int a = par[u]; a != -1; a = par[a]) if (gcd(nums[a], nums[u]) == 1) { r[u] = a; break; }
    return r;
}
int main() {
    bool ok = true;
    {
        vector<int> a = {2,3,3,2}; vector<vector<int>> e = {{0,1},{1,2},{1,3}};
        if (Solution().getCoprimes(a, e) != vector<int>{-1,0,0,1}) { ok = false; cout << "FAIL 1766 ex1\n"; }
    }
    {
        vector<int> a = {5,6,10,2,3,6,15}; vector<vector<int>> e = {{0,1},{0,2},{1,3},{1,4},{2,5},{2,6}};
        if (Solution().getCoprimes(a, e) != vector<int>{-1,0,-1,0,0,0,-1}) { ok = false; cout << "FAIL 1766 ex2\n"; }
    }
    mt19937 rng(29);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 15 + 1; vector<int> a(n); vector<vector<int>> e;
        for (auto& x : a) x = rng() % 50 + 1;
        for (int i = 1; i < n; i++) { int q = rng() % i; if (rng() % 2) e.push_back({q, i}); else e.push_back({i, q}); }
        if (Solution().getCoprimes(a, e) != brute(a, e)) { ok = false; cout << "FAIL 1766 brute\n"; }
    }
    {   // deep chain: no recursion problems
        int n = 100000; vector<int> a(n); vector<vector<int>> e; for (int i = 0; i < n; i++) a[i] = rng() % 50 + 1;
        for (int i = 1; i < n; i++) e.push_back({i - 1, i});
        if ((int)Solution().getCoprimes(a, e).size() != n) { ok = false; cout << "FAIL 1766 chain\n"; }
    }
    if (ok) cout << "OK 1766\n";
}
