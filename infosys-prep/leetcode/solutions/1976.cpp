// LC 1976 Number of Ways to Arrive at Destination
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countPaths(int n, vector<vector<int>>& roads) {
        const long long MOD = 1e9 + 7;
        vector<vector<pair<int,int>>> g(n);
        for (auto& r : roads) { g[r[0]].push_back({r[1], r[2]}); g[r[1]].push_back({r[0], r[2]}); }
        vector<long long> dist(n, LLONG_MAX), ways(n, 0);
        dist[0] = 0; ways[0] = 1;
        priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<>> pq;
        pq.push({0, 0});
        while (!pq.empty()) {
            auto [d, v] = pq.top(); pq.pop();
            if (d > dist[v]) continue;                   // stale entry
            for (auto [u, w] : g[v]) {
                if (d + w < dist[u]) {                   // strictly shorter: reset count
                    dist[u] = d + w; ways[u] = ways[v]; pq.push({dist[u], u});
                } else if (d + w == dist[u]) {           // another shortest way
                    ways[u] = (ways[u] + ways[v]) % MOD;
                }
            }
        }
        return ways[n - 1];
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    vector<vector<int>> a = {{0,6,7},{0,1,2},{1,2,3},{1,3,3},{6,3,3},{3,5,1},{6,5,1},{2,5,1},{0,4,5},{4,6,2}}; ok &= s.countPaths(7, a) == 4;
    vector<vector<int>> b = {{1,0,10}}; ok &= s.countPaths(2, b) == 1;
    // brute: Floyd distances + DFS counting on small random graphs
    mt19937 rng(13);
    for (int it = 0; it < 300; it++) {
        int n = rng() % 6 + 2; vector<vector<int>> r; set<pair<int,int>> used;
        for (int i = 1; i < n; i++) { int j = rng() % i; r.push_back({j, i, (int)(rng() % 3 + 1)}); used.insert({j, i}); }
        for (int t = 0; t < 5; t++) { int x = rng() % n, y = rng() % n; if (x > y) swap(x, y); if (x != y && !used.count({x, y})) { used.insert({x, y}); r.push_back({x, y, (int)(rng() % 3 + 1)}); } }
        vector<vector<long long>> D(n, vector<long long>(n, 1e18)); for (int i = 0; i < n; i++) D[i][i] = 0;
        for (auto& e : r) D[e[0]][e[1]] = D[e[1]][e[0]] = e[2];
        for (int m = 0; m < n; m++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) D[i][j] = min(D[i][j], D[i][m] + D[m][j]);
        long long cnt = 0; vector<bool> vis(n, false);
        function<void(int,long long)> dfs = [&](int v, long long d) { if (d > D[0][n - 1]) return; if (v == n - 1) { cnt++; return; }
            vis[v] = true; for (auto& e : r) for (int z = 0; z < 2; z++) { int a1 = e[z], b1 = e[1 - z]; if (a1 == v && !vis[b1]) dfs(b1, d + e[2]); } vis[v] = false; };
        dfs(0, 0);
        if (s.countPaths(n, r) != cnt) ok = false;
    }
    cout << (ok ? "OK 1976" : "FAIL 1976") << endl;
}
