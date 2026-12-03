// LC 3493 Properties Graph
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par;
    int find(int x) { return par[x] == x ? x : par[x] = find(par[x]); }
public:
    int numberOfComponents(vector<vector<int>>& properties, int k) {
        int n = properties.size();
        vector<bitset<101>> has(n);                 // distinct values of each row as a bitset
        for (int i = 0; i < n; i++)
            for (int v : properties[i]) has[i][v] = 1;
        par.resize(n);
        iota(par.begin(), par.end(), 0);
        int comps = n;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                if ((int)(has[i] & has[j]).count() >= k) {   // number of common distinct values
                    int a = find(i), b = find(j);
                    if (a != b) { par[a] = b; comps--; }
                }
        return comps;
    }
};
// ---- tests ----
int brute(vector<vector<int>> p, int k) {
    int n = p.size();
    vector<vector<int>> adj(n);
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j) {
        set<int> a(p[i].begin(), p[i].end()), b(p[j].begin(), p[j].end());
        int c = 0; for (int x : a) c += b.count(x);
        if (c >= k) adj[i].push_back(j);
    }
    vector<int> vis(n); int comps = 0;
    for (int i = 0; i < n; i++) if (!vis[i]) {
        comps++; vector<int> st{i}; vis[i] = 1;
        while (!st.empty()) { int u = st.back(); st.pop_back(); for (int v : adj[u]) if (!vis[v]) { vis[v] = 1; st.push_back(v); } }
    }
    return comps;
}
int main() {
    bool ok = true;
    vector<tuple<vector<vector<int>>, int, int>> tests = {
        {{{1,2},{1,1},{3,4},{4,5},{5,6},{7,7}}, 1, 3},
        {{{1,2,3},{2,3,4},{4,3,5}}, 2, 1},
        {{{1,1},{1,1}}, 2, 2},
    };
    for (auto& [p, k, exp] : tests) {
        int got = Solution().numberOfComponents(p, k);
        if (got != exp) { ok = false; cout << "FAIL 3493 got " << got << " exp " << exp << "\n"; }
    }
    mt19937 rng(3493);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 7 + 1, m = rng() % 4 + 1, k = rng() % m + 1;
        vector<vector<int>> p(n, vector<int>(m));
        for (auto& r : p) for (auto& x : r) x = rng() % 6 + 1;
        int a = Solution().numberOfComponents(p, k), b = brute(p, k);
        if (a != b) { ok = false; cout << "FAIL 3493 random got " << a << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 3493\n";
}
