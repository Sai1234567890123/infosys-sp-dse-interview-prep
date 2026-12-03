// LC 547 Number of Provinces
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findCircleNum(vector<vector<int>>& isConnected) {
        int n = isConnected.size(), provinces = 0;
        vector<bool> vis(n, false);
        for (int s = 0; s < n; s++) {
            if (vis[s]) continue;
            provinces++;                       // new unvisited city starts a new province
            vector<int> st{s}; vis[s] = true;
            while (!st.empty()) {              // iterative DFS over the adjacency matrix
                int u = st.back(); st.pop_back();
                for (int v = 0; v < n; v++)
                    if (isConnected[u][v] && !vis[v]) { vis[v] = true; st.push_back(v); }
            }
        }
        return provinces;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { Solution s; vector<vector<int>> g{{1,1,0},{1,1,0},{0,0,1}}; if (s.findCircleNum(g) != 2) ok = false; }
    { Solution s; vector<vector<int>> g{{1,0,0},{0,1,0},{0,0,1}}; if (s.findCircleNum(g) != 3) ok = false; }
    mt19937 rng(7);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 9 + 1; vector<vector<int>> g(n, vector<int>(n, 0));
        for (int i = 0; i < n; i++) { g[i][i] = 1; for (int j = i + 1; j < n; j++) if (rng() % 5 == 0) g[i][j] = g[j][i] = 1; }
        vector<int> p(n); iota(p.begin(), p.end(), 0);
        function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
        int c = n; for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (g[i][j] && f(i) != f(j)) { p[f(i)] = f(j); c--; }
        Solution s; if (s.findCircleNum(g) != c) ok = false;
    }
    puts(ok ? "OK 547" : "FAIL 547");
}
