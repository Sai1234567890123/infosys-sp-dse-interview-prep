// LC 2421 Number of Good Paths
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par;
    int find(int x) { while (par[x] != x) x = par[x] = par[par[x]]; return x; }
public:
    int numberOfGoodPaths(vector<int>& vals, vector<vector<int>>& edges) {
        int n = vals.size();
        par.resize(n); iota(par.begin(), par.end(), 0);
        // an edge can be used once both ends are allowed, i.e. at value max(vals[a], vals[b])
        sort(edges.begin(), edges.end(), [&](const vector<int>& a, const vector<int>& b) {
            return max(vals[a[0]], vals[a[1]]) < max(vals[b[0]], vals[b[1]]);
        });
        vector<int> order(n); iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return vals[a] < vals[b]; });
        long long ans = 0; int e = 0;
        for (int i = 0; i < n; ) {
            int j = i, v = vals[order[i]];
            while (j < n && vals[order[j]] == v) j++;          // group of nodes with value v
            while (e < (int)edges.size() && max(vals[edges[e][0]], vals[edges[e][1]]) <= v) {
                int a = find(edges[e][0]), b = find(edges[e][1]);
                if (a != b) par[a] = b;                         // components now hold only values <= v
                e++;
            }
            unordered_map<int, long long> cnt;                  // component -> nodes of value v in it
            for (int t = i; t < j; t++) cnt[find(order[t])]++;
            for (auto& [root, c] : cnt) ans += c * (c + 1) / 2; // pairs plus single-node paths
            i = j;
        }
        return (int)ans;
    }
};
// ---- tests ----
int brute(vector<int>& vals, vector<vector<int>>& edges) {
    int n = vals.size(); vector<vector<int>> adj(n); for (auto &e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
    int c = 0;
    for (int a = 0; a < n; a++) {
        vector<int> mx(n, -1); mx[a] = vals[a]; vector<int> st{a};
        while (!st.empty()) { int u = st.back(); st.pop_back(); for (int v : adj[u]) if (mx[v] < 0) { mx[v] = max(mx[u], vals[v]); st.push_back(v); } }
        for (int b = a; b < n; b++) if (vals[b] == vals[a] && mx[b] == vals[a]) c++;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> v{1,3,2,1,3}; vector<vector<int>> e{{0,1},{0,2},{2,3},{2,4}}; ok &= Solution().numberOfGoodPaths(v, e) == 6; }
    { vector<int> v{1,1,2,2,3}; vector<vector<int>> e{{0,1},{1,2},{2,3},{2,4}}; ok &= Solution().numberOfGoodPaths(v, e) == 7; }
    { vector<int> v{1}; vector<vector<int>> e{}; ok &= Solution().numberOfGoodPaths(v, e) == 1; }
    if (!ok) { cout << "FAIL 2421 examples\n"; return 0; }
    mt19937 rng(67);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 12; vector<int> v(n); for (auto &x : v) x = rng() % 4;
        vector<vector<int>> e; for (int i = 1; i < n; i++) e.push_back({i, (int)(rng() % i)});
        vector<vector<int>> e2 = e;
        if (Solution().numberOfGoodPaths(v, e2) != brute(v, e)) { cout << "FAIL 2421 brute\n"; return 0; }
    }
    cout << "OK 2421\n";
}
