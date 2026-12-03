// LC 1519 Number of Nodes in the Sub-Tree With the Same Label
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> countSubTrees(int n, vector<vector<int>>& edges, string labels) {
        vector<vector<int>> adj(n);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        vector<int> cnt(26, 0), before(n), ans(n), parent(n, -1);
        // iterative DFS: (node, childIndex); a 1e5-long chain would overflow recursion
        vector<pair<int, int>> st{{0, 0}};
        before[0] = cnt[labels[0] - 'a'];
        while (!st.empty()) {
            auto& [v, k] = st.back();
            if (k < (int)adj[v].size()) {
                int u = adj[v][k++];
                if (u == parent[v]) continue;
                parent[u] = v;
                before[u] = cnt[labels[u] - 'a'];          // count of this label before entering u
                st.push_back({u, 0});
            } else {
                int c = labels[v] - 'a';
                cnt[c]++;                                   // count v itself on the way out
                ans[v] = cnt[c] - before[v];                // growth during v's subtree = same-label nodes in it
                st.pop_back();
            }
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(int n, const vector<vector<int>>& edges, const string& lab) {
    vector<vector<int>> adj(n);
    for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
    vector<int> par(n, -1), order{0}; vector<bool> vis(n, false); vis[0] = true;
    for (size_t i = 0; i < order.size(); i++) for (int u : adj[order[i]]) if (!vis[u]) { vis[u] = true; par[u] = order[i]; order.push_back(u); }
    vector<int> ans(n, 0);
    for (int x = 0; x < n; x++) for (int v = x; v != -1; v = par[v]) if (lab[v] == lab[x]) ans[v]++;   // x counted for each same-label ancestor
    return ans;
}
int main() {
    bool ok = true;
    auto chk = [&](int n, vector<vector<int>> e, string l, vector<int> want, const char* tag) {
        auto r = Solution().countSubTrees(n, e, l);
        if (r != want) { ok = false; cout << "FAIL 1519 " << tag << "\n"; }
    };
    chk(7, {{0,1},{0,2},{1,4},{1,5},{2,3},{2,6}}, "abaedcd", {2,1,1,1,1,1,1}, "ex1");
    chk(4, {{0,1},{1,2},{0,3}}, "bbbb", {4,2,1,1}, "ex2");
    chk(5, {{0,1},{0,2},{1,3},{0,4}}, "aabab", {3,2,1,1,1}, "ex3");
    mt19937 rng(107);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12;
        vector<int> perm(n); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin() + 1, perm.end(), rng);
        vector<vector<int>> e;
        for (int i = 1; i < n; i++) { int p = perm[rng() % i]; if (rng() % 2) e.push_back({perm[i], p}); else e.push_back({p, perm[i]}); }
        string l(n, 'a'); for (auto& c : l) c = 'a' + rng() % 3;
        chk(n, e, l, brute(n, e, l), "brute");
    }
    {   // deep chain
        int n = 100000; vector<vector<int>> e; for (int i = 1; i < n; i++) e.push_back({i - 1, i});
        auto r = Solution().countSubTrees(n, e, string(n, 'z'));
        if (r[0] != n || r[n - 1] != 1) { ok = false; cout << "FAIL 1519 chain\n"; }
    }
    cout << (ok ? "OK 1519" : "FAIL 1519") << "\n";
}
