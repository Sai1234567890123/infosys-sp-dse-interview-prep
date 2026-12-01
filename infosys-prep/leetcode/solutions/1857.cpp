// LC 1857 Largest Color Value in a Directed Graph
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int largestPathValue(string colors, vector<vector<int>>& edges) {
        int n = colors.size();
        vector<vector<int>> adj(n);
        vector<int> indeg(n, 0);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); indeg[e[1]]++; }
        // cnt[v][c] = max number of colour c on any path that ends at v
        vector<array<int, 26>> cnt(n);
        for (auto& a : cnt) a.fill(0);
        queue<int> q;
        for (int v = 0; v < n; v++) if (indeg[v] == 0) q.push(v);
        int seen = 0, ans = 0;
        while (!q.empty()) {                          // Kahn's topological order
            int u = q.front(); q.pop(); seen++;
            cnt[u][colors[u] - 'a']++;                // count u's own colour
            ans = max(ans, cnt[u][colors[u] - 'a']);
            for (int v : adj[u]) {
                for (int c = 0; c < 26; c++) cnt[v][c] = max(cnt[v][c], cnt[u][c]); // extend best paths into v
                if (--indeg[v] == 0) q.push(v);
            }
        }
        return seen < n ? -1 : ans;                   // some node never reached indegree 0 -> cycle
    }
};
// ---- tests ----
int n_; string col_; vector<vector<int>> adj_; int best_;
void walk(int u, array<int, 26> c) { c[col_[u] - 'a']++; best_ = max(best_, *max_element(c.begin(), c.end())); for (int v : adj_[u]) walk(v, c); }
int brute(string colors, vector<vector<int>> edges) {
    n_ = colors.size(); col_ = colors; adj_.assign(n_, {});
    for (auto& e : edges) adj_[e[0]].push_back(e[1]);
    // cycle check by DFS colouring
    vector<int> st(n_, 0); bool cyc = false;
    function<void(int)> dfs = [&](int u) { st[u] = 1; for (int v : adj_[u]) { if (st[v] == 1) cyc = true; else if (!st[v]) dfs(v); } st[u] = 2; };
    for (int i = 0; i < n_; i++) if (!st[i]) dfs(i);
    if (cyc) return -1;
    best_ = 0; for (int i = 0; i < n_; i++) { array<int, 26> c{}; walk(i, c); }
    return best_;
}
int main() {
    bool ok = true;
    vector<string> cs = {"abaca","a"}; vector<vector<vector<int>>> es = {{{0,1},{0,2},{2,3},{3,4}},{{0,0}}}; vector<int> out = {3,-1};
    for (int i = 0; i < 2; i++) if (Solution().largestPathValue(cs[i], es[i]) != out[i]) { ok = false; cout << "FAIL 1857 ex" << i + 1 << "\n"; }
    mt19937 rng(6);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 6 + 1; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 3);
        vector<vector<int>> e; int m = rng() % 8;
        for (int i = 0; i < m; i++) { int a = rng() % n, b = rng() % n; if (rng() % 4 && a > b) swap(a, b); e.push_back({a, b}); }
        if (Solution().largestPathValue(s, e) != brute(s, e)) { ok = false; cout << "FAIL 1857 brute\n"; }
    }
    if (ok) cout << "OK 1857\n";
}
