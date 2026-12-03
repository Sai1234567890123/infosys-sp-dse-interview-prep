// LC 3604 Minimum Time to Reach Destination in Directed Graph
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minTime(int n, vector<vector<int>>& edges) {
        vector<vector<array<int,3>>> g(n);   // u -> {v, start, end}
        for (auto& e : edges) g[e[0]].push_back({e[1], e[2], e[3]});
        const long long INF = LLONG_MAX;
        vector<long long> dist(n, INF);      // earliest arrival time at each node
        priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<>> pq;
        dist[0] = 0; pq.push({0, 0});
        while (!pq.empty()) {
            auto [t, u] = pq.top(); pq.pop();
            if (t != dist[u]) continue;       // stale entry
            if (u == n - 1) return (int)t;
            for (auto& [v, s, e] : g[u]) {
                if (t > e) continue;          // edge window already closed
                long long arrive = max(t, (long long)s) + 1;   // wait until it opens, then 1 unit to cross
                if (arrive < dist[v]) { dist[v] = arrive; pq.push({arrive, v}); }
            }
        }
        return -1;
    }
};
// ---- tests ----
int brute(int n, const vector<vector<int>>& edges, int T) {   // time-step simulation of reachable nodes
    vector<bool> reach(n, false); reach[0] = true;
    for (int t = 0; t <= T; t++) {
        if (reach[n - 1]) return t;
        vector<bool> nx = reach;          // waiting keeps every node
        for (auto& e : edges) if (reach[e[0]] && e[2] <= t && t <= e[3]) nx[e[1]] = true;
        reach = nx;
    }
    return -1;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{0,1,0,1},{1,2,2,5}}; ok &= Solution().minTime(3, e) == 3; }
    { vector<vector<int>> e{{0,1,0,3},{1,3,7,8},{0,2,1,5},{2,3,4,7}}; ok &= Solution().minTime(4, e) == 5; }
    { vector<vector<int>> e{{1,0,1,3},{1,2,3,5}}; ok &= Solution().minTime(3, e) == -1; }
    if (!ok) { cout << "FAIL 3604 examples\n"; return 0; }
    mt19937 rng(151);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 6, m = rng() % 10; vector<vector<int>> e;
        for (int i = 0; i < m && n > 1; i++) { int u = rng() % n, v = rng() % n; if (u == v) continue; int s = rng() % 10, len = rng() % 5; e.push_back({u, v, s, s + len}); }
        if (Solution().minTime(n, e) != brute(n, e, 30)) { ok = false; break; }
    }
    cout << (ok ? "OK 3604" : "FAIL 3604 brute") << "\n";
}
