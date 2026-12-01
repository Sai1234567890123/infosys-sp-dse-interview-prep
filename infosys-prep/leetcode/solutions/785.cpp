// LC 785 Is Graph Bipartite?
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isBipartite(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> color(n, -1);
        for (int s = 0; s < n; s++) {                  // graph may be disconnected
            if (color[s] != -1) continue;
            color[s] = 0;
            queue<int> q; q.push(s);
            while (!q.empty()) {
                int u = q.front(); q.pop();
                for (int v : graph[u]) {
                    if (color[v] == -1) { color[v] = color[u] ^ 1; q.push(v); }   // opposite side
                    else if (color[v] == color[u]) return false;                   // edge inside one side
                }
            }
        }
        return true;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    { vector<vector<int>> g{{1,2,3},{0,2},{0,1,3},{0,2}}; if (s.isBipartite(g) != false) ok = false; }
    { vector<vector<int>> g{{1,3},{0,2},{1,3},{0,2}}; if (s.isBipartite(g) != true) ok = false; }
    mt19937 rng(26);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 9 + 1; vector<vector<int>> g(n); vector<pair<int,int>> es;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (rng() % 4 == 0) { g[i].push_back(j); g[j].push_back(i); es.push_back({i, j}); }
        bool e = false;
        for (int m = 0; m < (1 << n) && !e; m++) { bool good = true; for (auto [a, b] : es) if (((m >> a) & 1) == ((m >> b) & 1)) good = false; if (good) e = true; }
        if (s.isBipartite(g) != e) ok = false;
    }
    puts(ok ? "OK 785" : "FAIL 785");
}
