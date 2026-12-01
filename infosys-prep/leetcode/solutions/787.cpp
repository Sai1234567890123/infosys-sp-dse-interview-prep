// LC 787 Cheapest Flights Within K Stops
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        const int INF = INT_MAX;
        vector<int> dist(n, INF);
        dist[src] = 0;
        // Bellman-Ford limited to k+1 rounds: after round r, dist = cheapest using at most r flights
        for (int round = 0; round <= k; round++) {
            vector<int> nd = dist;                          // relax from the previous round only
            for (auto& f : flights)
                if (dist[f[0]] != INF && dist[f[0]] + f[2] < nd[f[1]])
                    nd[f[1]] = dist[f[0]] + f[2];
            dist = nd;
        }
        return dist[dst] == INF ? -1 : dist[dst];
    }
};
// ---- tests ----
int best;
void dfs(vector<vector<int>>& f, int u, int dst, int left, int cost) { // all paths with <= k+1 flights
    if (u == dst) { if (best < 0 || cost < best) best = cost; return; }
    if (left == 0) return;
    for (auto& e : f) if (e[0] == u) dfs(f, e[1], dst, left - 1, cost + e[2]);
}
int main() {
    bool ok = true;
    vector<vector<int>> f1 = {{0,1,100},{1,2,100},{2,0,100},{1,3,600},{2,3,200}}, f2 = {{0,1,100},{1,2,100},{0,2,500}};
    if (Solution().findCheapestPrice(4, f1, 0, 3, 1) != 700) { ok = false; cout << "FAIL 787 ex1\n"; }
    if (Solution().findCheapestPrice(3, f2, 0, 2, 1) != 200) { ok = false; cout << "FAIL 787 ex2\n"; }
    if (Solution().findCheapestPrice(3, f2, 0, 2, 0) != 500) { ok = false; cout << "FAIL 787 ex3\n"; }
    mt19937 rng(25);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 5 + 2; vector<vector<int>> f;
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j && rng() % 3 == 0) f.push_back({i, j, (int)(rng() % 20 + 1)});
        int src = rng() % n, dst = rng() % n; if (src == dst) continue; int k = rng() % n;
        best = -1; dfs(f, src, dst, k + 1, 0);
        if (Solution().findCheapestPrice(n, f, src, dst, k) != best) { ok = false; cout << "FAIL 787 brute\n"; }
    }
    if (ok) cout << "OK 787\n";
}
