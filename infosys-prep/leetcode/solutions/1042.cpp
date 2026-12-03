// LC 1042 Flower Planting With No Adjacent
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> gardenNoAdj(int n, vector<vector<int>>& paths) {
        vector<vector<int>> adj(n);
        for (auto& p : paths) {
            adj[p[0] - 1].push_back(p[1] - 1);
            adj[p[1] - 1].push_back(p[0] - 1);
        }
        vector<int> color(n, 0);
        for (int u = 0; u < n; u++) {
            bool used[5] = {false};
            for (int v : adj[u]) used[color[v]] = true;   // at most 3 neighbours block at most 3 colours
            for (int c = 1; c <= 4; c++)
                if (!used[c]) { color[u] = c; break; }    // so a free colour always exists
        }
        return color;
    }
};
// ---- tests ----
bool valid(int n, const vector<vector<int>>& paths, const vector<int>& r) {
    if ((int)r.size() != n) return false;
    for (int x : r) if (x < 1 || x > 4) return false;
    for (auto& p : paths) if (r[p[0] - 1] == r[p[1] - 1]) return false;
    return true;
}
int main() {
    bool ok = true;
    { vector<vector<int>> p{{1,2},{2,3},{3,1}}; ok &= valid(3, p, Solution().gardenNoAdj(3, p)); }
    { vector<vector<int>> p{{1,2},{3,4}}; ok &= valid(4, p, Solution().gardenNoAdj(4, p)); }
    { vector<vector<int>> p{{1,2},{2,3},{3,4},{4,1},{1,3},{2,4}}; ok &= valid(4, p, Solution().gardenNoAdj(4, p)); }
    mt19937 rng(89);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> deg(n, 0); set<pair<int, int>> seen; vector<vector<int>> p;
        for (int t = 0; t < 3 * n; t++) {
            int a = rng() % n, b = rng() % n; if (a == b || deg[a] == 3 || deg[b] == 3 || seen.count({min(a, b), max(a, b)})) continue;
            seen.insert({min(a, b), max(a, b)}); deg[a]++; deg[b]++; p.push_back({a + 1, b + 1});
        }
        if (!valid(n, p, Solution().gardenNoAdj(n, p))) ok = false;
    }
    cout << (ok ? "OK 1042" : "FAIL 1042") << "\n";
}
