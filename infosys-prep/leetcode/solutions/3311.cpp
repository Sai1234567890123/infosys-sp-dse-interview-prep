// LC 3311 Construct 2D Grid Matching Graph Layout
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> constructGridLayout(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        vector<int> deg(n);
        for (int i = 0; i < n; i++) deg[i] = adj[i].size();
        // a corner has the smallest degree (1 in a single row, else 2)
        int start = min_element(deg.begin(), deg.end()) - deg.begin();
        vector<bool> used(n, false);
        vector<int> row = {start}; used[start] = true;
        if (deg[start] == 1) {
            // 1 x n grid: just walk the path
            while ((int)row.size() < n)
                for (int nb : adj[row.back()]) if (!used[nb]) { used[nb] = true; row.push_back(nb); break; }
            return {row};
        }
        // first row: walk along the border, always to the unused neighbour of smallest degree,
        // until we reach the next corner (degree 2)
        do {
            int best = -1;
            for (int nb : adj[row.back()]) if (!used[nb] && (best == -1 || deg[nb] < deg[best])) best = nb;
            used[best] = true; row.push_back(best);
        } while (deg[row.back()] != 2);
        vector<vector<int>> grid = {row};
        int width = row.size();
        // every next row: each cell's only unused neighbour is the cell right below it
        while ((int)grid.size() * width < n) {
            vector<int> nxt;
            for (int u : grid.back())
                for (int nb : adj[u]) if (!used[nb]) { used[nb] = true; nxt.push_back(nb); break; }
            grid.push_back(nxt);
        }
        return grid;
    }
};
// ---- tests ----
bool valid(int n, vector<vector<int>>& edges, vector<vector<int>>& g) {
    if (g.empty()) return false;
    size_t w = g[0].size(); vector<int> seen(n, 0); int cnt = 0;
    for (auto& r : g) { if (r.size() != w) return false; for (int x : r) { if (x < 0 || x >= n || seen[x]) return false; seen[x] = 1; cnt++; } }
    if (cnt != n) return false;
    set<pair<int,int>> es; for (auto& e : edges) es.insert({min(e[0], e[1]), max(e[0], e[1])});
    int adjPairs = 0;
    for (size_t i = 0; i < g.size(); i++) for (size_t j = 0; j < w; j++) {
        if (j + 1 < w) { adjPairs++; if (!es.count({min(g[i][j], g[i][j + 1]), max(g[i][j], g[i][j + 1])})) return false; }
        if (i + 1 < g.size()) { adjPairs++; if (!es.count({min(g[i][j], g[i + 1][j]), max(g[i][j], g[i + 1][j])})) return false; }
    }
    return adjPairs == (int)es.size();   // grid neighbours are exactly the edges
}
int main() {
    bool ok = true;
    { vector<vector<int>> e = {{0,1},{0,2},{1,3},{2,3}}; auto g = Solution().constructGridLayout(4, e); if (!valid(4, e, g)) { ok = false; cout << "FAIL 3311 ex1\n"; } }
    { vector<vector<int>> e = {{0,1},{1,3},{2,3},{2,4}}; auto g = Solution().constructGridLayout(5, e); if (!valid(5, e, g)) { ok = false; cout << "FAIL 3311 ex2\n"; } }
    { vector<vector<int>> e = {{0,1},{0,4},{0,5},{1,7},{2,3},{2,4},{2,5},{3,6},{4,6},{4,7},{6,8},{7,8}}; auto g = Solution().constructGridLayout(9, e); if (!valid(9, e, g)) { ok = false; cout << "FAIL 3311 ex3\n"; } }
    mt19937 rng(26);
    for (int t = 0; t < 400 && ok; t++) {
        int r = rng() % 5 + 1, c = rng() % 5 + 1; if (r * c < 2) continue; int n = r * c;
        vector<int> lab(n); iota(lab.begin(), lab.end(), 0); shuffle(lab.begin(), lab.end(), rng);
        vector<vector<int>> e;
        for (int i = 0; i < r; i++) for (int j = 0; j < c; j++) {
            int a = lab[i * c + j];
            if (j + 1 < c) { int b = lab[i * c + j + 1]; e.push_back({min(a, b), max(a, b)}); }
            if (i + 1 < r) { int b = lab[(i + 1) * c + j]; e.push_back({min(a, b), max(a, b)}); }
        }
        shuffle(e.begin(), e.end(), rng);
        auto g = Solution().constructGridLayout(n, e);
        if (!valid(n, e, g)) { ok = false; cout << "FAIL 3311 random " << r << "x" << c << "\n"; }
    }
    if (ok) cout << "OK 3311\n";
}
