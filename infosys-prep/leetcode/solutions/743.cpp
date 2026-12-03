// LC 743 Network Delay Time
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int,int>>> adj(n + 1);
        for (auto& t : times) adj[t[0]].push_back({t[1], t[2]});
        vector<int> dist(n + 1, INT_MAX);
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq; // (dist, node), smallest first
        dist[k] = 0; pq.push({0, k});
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d > dist[u]) continue;        // stale entry
            for (auto [v, w] : adj[u])
                if (d + w < dist[v]) { dist[v] = d + w; pq.push({dist[v], v}); }
        }
        int ans = 0;
        for (int i = 1; i <= n; i++) {
            if (dist[i] == INT_MAX) return -1; // some node never hears the signal
            ans = max(ans, dist[i]);          // all nodes received = the slowest one
        }
        return ans;
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& t, int n, int k) { // Floyd-Warshall
    const int INF = 1e9; vector<vector<int>> d(n + 1, vector<int>(n + 1, INF));
    for (int i = 1; i <= n; i++) d[i][i] = 0;
    for (auto& e : t) d[e[0]][e[1]] = min(d[e[0]][e[1]], e[2]);
    for (int m = 1; m <= n; m++) for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) d[i][j] = min(d[i][j], d[i][m] + d[m][j]);
    int a = 0; for (int i = 1; i <= n; i++) { if (d[k][i] >= INF) return -1; a = max(a, d[k][i]); } return a;
}
int main() {
    bool ok = true;
    vector<vector<int>> t1 = {{2,1,1},{2,3,1},{3,4,1}}, t2 = {{1,2,1}};
    if (Solution().networkDelayTime(t1, 4, 2) != 2) { ok = false; cout << "FAIL 743 ex1\n"; }
    if (Solution().networkDelayTime(t2, 2, 1) != 1) { ok = false; cout << "FAIL 743 ex2\n"; }
    if (Solution().networkDelayTime(t2, 2, 2) != -1) { ok = false; cout << "FAIL 743 ex3\n"; }
    mt19937 rng(14);
    for (int it = 0; it < 400; it++) {
        int n = rng() % 6 + 1, k = rng() % n + 1; set<pair<int,int>> used; vector<vector<int>> t;
        for (int e = 0; e < 12; e++) { int u = rng() % n + 1, v = rng() % n + 1; if (u != v && used.insert({u, v}).second) t.push_back({u, v, int(rng() % 101)}); }
        if (Solution().networkDelayTime(t, n, k) != brute(t, n, k)) { ok = false; cout << "FAIL 743 brute\n"; break; }
    }
    if (ok) cout << "OK 743\n";
}
