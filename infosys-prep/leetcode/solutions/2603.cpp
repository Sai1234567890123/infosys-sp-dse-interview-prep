// LC 2603 Collect Coins in a Tree
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int collectTheCoins(vector<int>& coins, vector<vector<int>>& edges) {
        int n = coins.size();
        vector<vector<int>> g(n);
        vector<int> deg(n, 0);
        for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); deg[e[0]]++; deg[e[1]]++; }
        int left = n - 1;                       // edges still in the trimmed tree
        vector<bool> removed(n, false);
        // Phase 1: repeatedly strip leaves that hold no coin (they are never needed)
        queue<int> q;
        for (int i = 0; i < n; i++) if (deg[i] == 1 && coins[i] == 0) q.push(i);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            if (deg[u] != 1) continue;          // may already be cut off
            removed[u] = true; deg[u] = 0; left--;
            for (int v : g[u]) if (!removed[v]) {
                if (--deg[v] == 1 && coins[v] == 0) q.push(v);
            }
        }
        // Phase 2: every leaf now has a coin; we only need to get within distance 2,
        // so strip two full layers of leaves
        for (int round = 0; round < 2; round++) {
            vector<int> leaves;
            for (int i = 0; i < n; i++) if (!removed[i] && deg[i] == 1) leaves.push_back(i);
            for (int u : leaves) {
                removed[u] = true; deg[u] = 0; left--;
                for (int v : g[u]) if (!removed[v]) deg[v]--;
            }
        }
        return max(left, 0) * 2;                // walk every remaining edge twice
    }
};
// ---- tests ----
int brute(vector<int>& coins, vector<vector<int>>& edges) {
    int n = coins.size(); vector<vector<int>> d(n, vector<int>(n, 1e9));
    for (int i = 0; i < n; i++) d[i][i] = 0;
    for (auto& e : edges) d[e[0]][e[1]] = d[e[1]][e[0]] = 1;
    for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    int best = INT_MAX;
    for (int S = 1; S < (1 << n); S++) {       // S = set of vertices the walk visits
        bool cover = true;
        for (int c = 0; c < n && cover; c++) if (coins[c]) {
            bool f = false; for (int v = 0; v < n; v++) if ((S >> v & 1) && d[c][v] <= 2) f = true;
            cover = f;
        }
        if (!cover) continue;
        int cnt = 0;                           // edge is in Steiner tree iff both sides contain S vertices
        for (auto& e : edges) {
            int a = e[0], b = e[1]; bool sa = false, sb = false;
            for (int v = 0; v < n; v++) if (S >> v & 1) { if (d[v][a] < d[v][b]) sa = true; else sb = true; }
            if (sa && sb) cnt++;
        }
        best = min(best, 2 * cnt);
    }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> c = {{1,0,0,0,0,1},{0,0,0,1,1,0,0,1}};
    vector<vector<vector<int>>> e = {{{0,1},{1,2},{2,3},{3,4},{4,5}},{{0,1},{0,2},{1,3},{1,4},{2,5},{5,6},{5,7}}};
    vector<int> out = {2, 2};
    for (int i = 0; i < 2; i++) { int got = Solution().collectTheCoins(c[i], e[i]); if (got != out[i]) { ok = false; cout << "FAIL 2603 ex" << i + 1 << " got " << got << "\n"; } }
    mt19937 rng(3);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 11 + 1; vector<int> co(n); for (auto& x : co) x = rng() % 3 == 0;
        vector<vector<int>> ed; for (int i = 1; i < n; i++) ed.push_back({(int)(rng() % i), i});
        int a = Solution().collectTheCoins(co, ed), b = brute(co, ed);
        if (a != b) { ok = false; cout << "FAIL 2603 brute " << a << " " << b << "\n"; }
    }
    if (ok) cout << "OK 2603\n";
}
