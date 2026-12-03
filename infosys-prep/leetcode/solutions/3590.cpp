// LC 3590 Kth Smallest Path XOR Sum
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
// ordered set: find_by_order(k) returns the k-th smallest (0-based) in O(log n)
typedef tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> OSet;
class Solution {
public:
    vector<int> kthSmallest(vector<int>& par, vector<int>& vals, vector<vector<int>>& queries) {
        int n = par.size();
        vector<vector<int>> children(n), qAt(n);
        for (int i = 1; i < n; i++) children[par[i]].push_back(i);
        for (int j = 0; j < (int)queries.size(); j++) qAt[queries[j][0]].push_back(j);
        // BFS order: parents before children (avoids deep recursion)
        vector<int> order{0}, px(n);
        px[0] = vals[0];
        for (int i = 0; i < (int)order.size(); i++)
            for (int c : children[order[i]]) { px[c] = px[order[i]] ^ vals[c]; order.push_back(c); }
        vector<OSet> st(n);
        for (int u = 0; u < n; u++) st[u].insert(px[u]);
        vector<int> ans(queries.size());
        // reverse BFS order: every child is merged into u before u is processed
        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];
            for (int j : qAt[u]) {
                int k = queries[j][1];
                ans[j] = k <= (int)st[u].size() ? *st[u].find_by_order(k - 1) : -1;
            }
            if (u == 0) break;
            int p = par[u];
            if (st[p].size() < st[u].size()) st[p].swap(st[u]);   // small-to-large: keep the bigger set
            for (int v : st[u]) st[p].insert(v);                  // duplicates are ignored (distinct XORs)
            OSet().swap(st[u]);                                    // free memory
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> p{-1,0,0}, v{1,1,1}; vector<vector<int>> q{{0,1},{0,2},{0,3}};
      ok &= Solution().kthSmallest(p, v, q) == vector<int>({0,1,-1}); }
    { vector<int> p{-1,0,1}, v{5,2,7}; vector<vector<int>> q{{0,1},{1,2},{1,3},{2,1}};
      ok &= Solution().kthSmallest(p, v, q) == vector<int>({0,7,-1,0}); }
    if (!ok) { cout << "FAIL 3590 examples\n"; return 0; }
    mt19937 rng(61);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 10; vector<int> p(n), v(n); p[0] = -1;
        for (int i = 1; i < n; i++) p[i] = rng() % i;
        for (auto &x : v) x = rng() % 8;
        // relabel randomly so parents can have larger ids
        vector<int> perm(n); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin() + 1, perm.end(), rng);
        vector<int> P(n), V(n); for (int i = 0; i < n; i++) { V[perm[i]] = v[i]; P[perm[i]] = i == 0 ? -1 : perm[p[i]]; }
        vector<int> px(n);
        for (int i = 0; i < n; i++) { int x = 0, c = i; while (c != -1) { x ^= V[c]; c = P[c]; } px[i] = x; }
        int q = 1 + rng() % 6; vector<vector<int>> qs(q); vector<int> exp(q);
        for (int j = 0; j < q; j++) {
            int u = rng() % n, k = 1 + rng() % n; qs[j] = {u, k};
            set<int> s; for (int i = 0; i < n; i++) { int c = i; while (c != -1 && c != u) c = P[c]; if (c == u) s.insert(px[i]); }
            exp[j] = k <= (int)s.size() ? *next(s.begin(), k - 1) : -1;
        }
        if (Solution().kthSmallest(P, V, qs) != exp) { cout << "FAIL 3590 brute\n"; return 0; }
    }
    cout << "OK 3590\n";
}
