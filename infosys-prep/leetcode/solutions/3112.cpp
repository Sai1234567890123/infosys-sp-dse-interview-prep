// LC 3112 Minimum Time to Visit Disappearing Nodes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> minimumTime(int n, vector<vector<int>>& edges, vector<int>& disappear) {
        vector<vector<pair<int, int>>> adj(n);
        for (auto &e : edges) { adj[e[0]].push_back({e[1], e[2]}); adj[e[1]].push_back({e[0], e[2]}); }
        vector<int> dist(n, -1);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;   // (time, node), smallest first
        dist[0] = 0; pq.push({0, 0});
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d != dist[u]) continue;                   // stale entry
            for (auto [v, w] : adj[u]) {
                int nd = d + w;
                // usual Dijkstra relax, but we must arrive strictly before v disappears
                if (nd < disappear[v] && (dist[v] == -1 || nd < dist[v])) {
                    dist[v] = nd; pq.push({nd, v});
                }
            }
        }
        return dist;                                      // -1 stays for unreachable nodes
    }
};
// ---- tests ----
vector<int> brute(int n, vector<vector<int>>& e, vector<int>& dis) {   // Bellman-Ford with the same arrival rule
    const int INF = INT_MAX; vector<int> d(n, INF); d[0] = 0;
    for (int it = 0; it < n; it++) for (auto &x : e) for (int s = 0; s < 2; s++) {
        int u = s ? x[1] : x[0], v = s ? x[0] : x[1];
        if (d[u] != INF && d[u] + x[2] < dis[v] && d[u] + x[2] < d[v]) d[v] = d[u] + x[2];
    }
    for (auto &x : d) if (x == INF) x = -1;
    return d;
}
int main() {
    bool ok = true;
    auto chk = [&](int n, vector<vector<int>> e, vector<int> dis, vector<int> exp) { auto r = Solution().minimumTime(n, e, dis); if (r != exp) { ok = false; cout << "mismatch\n"; } };
    chk(3, {{0,1,2},{1,2,1},{0,2,4}}, {1,1,5}, {0,-1,4});
    chk(3, {{0,1,2},{1,2,1},{0,2,4}}, {1,3,5}, {0,2,3});
    chk(2, {{0,1,1}}, {1,1}, {0,-1});
    mt19937 rng(149);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 7, m = rng() % 12; vector<vector<int>> e;
        for (int t = 0; t < m; t++) e.push_back({(int)(rng() % n), (int)(rng() % n), (int)(1 + rng() % 5)});
        vector<int> dis(n); for (auto &x : dis) x = 1 + rng() % 15;
        chk(n, e, dis, brute(n, e, dis));
    }
    cout << (ok ? "OK 3112" : "FAIL 3112") << "\n";
}
