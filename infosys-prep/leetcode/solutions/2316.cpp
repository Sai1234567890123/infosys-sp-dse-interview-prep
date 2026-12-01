// LC 2316 Count Unreachable Pairs of Nodes in an Undirected Graph
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par;
    int find(int x) { while (par[x] != x) x = par[x] = par[par[x]]; return x; }
public:
    long long countPairs(int n, vector<vector<int>>& edges) {
        par.resize(n); iota(par.begin(), par.end(), 0);
        for (auto &e : edges) par[find(e[0])] = find(e[1]);   // union the endpoints
        vector<long long> sz(n, 0);
        for (int i = 0; i < n; i++) sz[find(i)]++;            // component sizes
        long long ans = 0, seen = 0;
        for (int i = 0; i < n; i++) if (sz[i]) {
            ans += sz[i] * seen;                               // pair this component with earlier ones
            seen += sz[i];
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { Solution s; vector<vector<int>> e{{0,1},{0,2},{1,2}}; if (s.countPairs(3, e) != 0) ok = false; }
    { Solution s; vector<vector<int>> e{{0,2},{0,5},{2,4},{1,6},{5,4}}; if (s.countPairs(7, e) != 14) ok = false; }
    mt19937 rng(6);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 9 + 1; vector<vector<int>> e; vector<vector<int>> r(n, vector<int>(n, 0));
        for (int i = 0; i < n; i++) r[i][i] = 1;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (rng() % 4 == 0) { e.push_back({i, j}); r[i][j] = r[j][i] = 1; }
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (r[i][k] && r[k][j]) r[i][j] = 1;
        long long c = 0; for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (!r[i][j]) c++;
        Solution s; if (s.countPairs(n, e) != c) ok = false;
    }
    puts(ok ? "OK 2316" : "FAIL 2316");
}
