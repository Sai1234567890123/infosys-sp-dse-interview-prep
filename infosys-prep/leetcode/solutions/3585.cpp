// LC 3585 Find Weighted Median Node in Tree
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findMedian(int n, vector<vector<int>>& edges, vector<vector<int>>& queries) {
        int LOG = 1;
        while ((1 << LOG) < n) LOG++;
        vector<vector<pair<int,int>>> g(n);
        for (auto& e : edges) { g[e[0]].push_back({e[1], e[2]}); g[e[1]].push_back({e[0], e[2]}); }
        vector<vector<int>> up(LOG + 1, vector<int>(n, 0));
        vector<int> depth(n, 0);
        vector<long long> dist(n, 0);            // weighted distance from root 0
        // iterative DFS from root 0 to fill parent, depth, dist
        vector<int> st = {0}; vector<bool> seen(n, false); seen[0] = true;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            for (auto [v, w] : g[u]) if (!seen[v]) {
                seen[v] = true; up[0][v] = u; depth[v] = depth[u] + 1; dist[v] = dist[u] + w; st.push_back(v);
            }
        }
        for (int k = 1; k <= LOG; k++)
            for (int v = 0; v < n; v++) up[k][v] = up[k - 1][up[k - 1][v]];
        auto lca = [&](int a, int b) {
            if (depth[a] < depth[b]) swap(a, b);
            for (int k = LOG; k >= 0; k--) if (depth[a] - (1 << k) >= depth[b]) a = up[k][a];
            if (a == b) return a;
            for (int k = LOG; k >= 0; k--) if (up[k][a] != up[k][b]) { a = up[k][a]; b = up[k][b]; }
            return up[0][a];
        };
        vector<int> ans;
        for (auto& qu : queries) {
            int u = qu[0], v = qu[1], l = lca(u, v);
            long long total = dist[u] + dist[v] - 2 * dist[l];
            if (2 * (dist[u] - dist[l]) >= total) {
                // median lies on u -> l: the closest ancestor x of u with 2*(dist[u]-dist[x]) >= total
                if (total == 0) { ans.push_back(u); continue; }
                int x = u;   // climb while the ancestor reached is still short of half
                for (int k = LOG; k >= 0; k--) {
                    int a = up[k][x];
                    if (depth[a] >= depth[l] && 2 * (dist[u] - dist[a]) < total) x = a;
                }
                ans.push_back(up[0][x]);          // one step further reaches half
            } else {
                // median lies on l -> v: the highest node x on that side with 2*(dist(u,x)) >= total
                int x = v;   // v itself satisfies it; climb while the ancestor still does
                for (int k = LOG; k >= 0; k--) {
                    int a = up[k][x];
                    if (depth[a] > depth[l] && 2 * (dist[u] - 2 * dist[l] + dist[a]) >= total) x = a;
                }
                ans.push_back(x);
            }
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(int n, vector<vector<int>>& edges, vector<vector<int>>& queries) {
    vector<vector<pair<int,int>>> g(n);
    for (auto& e : edges) { g[e[0]].push_back({e[1], e[2]}); g[e[1]].push_back({e[0], e[2]}); }
    vector<int> res;
    for (auto& q : queries) {
        int u = q[0], v = q[1]; vector<int> par(n, -1), pw(n, 0); par[u] = u;
        queue<int> bq; bq.push(u);
        while (!bq.empty()) { int x = bq.front(); bq.pop(); for (auto [y, w] : g[x]) if (par[y] < 0) { par[y] = x; pw[y] = w; bq.push(y); } }
        vector<int> path; vector<long long> wts; for (int x = v; x != u; x = par[x]) { path.push_back(x); wts.push_back(pw[x]); }
        path.push_back(u); reverse(path.begin(), path.end()); reverse(wts.begin(), wts.end());
        long long tot = 0; for (auto w : wts) tot += w;
        long long s = 0; int ansx = -1;
        for (size_t i = 0; i < path.size(); i++) { if (i) s += wts[i - 1]; if (2 * s >= tot) { ansx = path[i]; break; } }
        res.push_back(ansx);
    }
    return res;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e = {{0,1,7}}, q = {{1,0},{0,1}}; if (Solution().findMedian(2, e, q) != vector<int>{0,1}) { ok = false; cout << "FAIL 3585 ex1\n"; } }
    { vector<vector<int>> e = {{0,1,2},{2,0,4}}, q = {{0,1},{2,0},{1,2}}; if (Solution().findMedian(3, e, q) != vector<int>{1,0,2}) { ok = false; cout << "FAIL 3585 ex2\n"; } }
    { vector<vector<int>> e = {{0,1,2},{0,2,5},{1,3,1},{2,4,3}}, q = {{3,4},{1,2}}; if (Solution().findMedian(5, e, q) != vector<int>{2,2}) { ok = false; cout << "FAIL 3585 ex3\n"; } }
    mt19937 rng(11);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 12 + 2; vector<vector<int>> e, q;
        for (int i = 1; i < n; i++) { int p = rng() % i; if (rng() % 2) e.push_back({p, i, (int)(rng() % 6 + 1)}); else e.push_back({i, p, (int)(rng() % 6 + 1)}); }
        for (int j = 0; j < 20; j++) q.push_back({(int)(rng() % n), (int)(rng() % n)});
        if (Solution().findMedian(n, e, q) != brute(n, e, q)) { ok = false; cout << "FAIL 3585 brute\n"; }
    }
    if (ok) cout << "OK 3585\n";
}
