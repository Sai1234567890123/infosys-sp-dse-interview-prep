// LC 2039 The Time When the Network Becomes Idle
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int networkBecomesIdle(vector<vector<int>>& edges, vector<int>& patience) {
        int n = patience.size();
        vector<vector<int>> g(n);
        for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
        vector<int> dist(n, -1);
        queue<int> q; q.push(0); dist[0] = 0;
        while (!q.empty()) {                       // BFS: shortest hop count to the master
            int u = q.front(); q.pop();
            for (int v : g[u]) if (dist[v] < 0) { dist[v] = dist[u] + 1; q.push(v); }
        }
        int ans = 0;
        for (int i = 1; i < n; i++) {
            int t = 2 * dist[i];                   // round-trip time of one message
            int lastSend = (t - 1) / patience[i] * patience[i];   // last resend strictly before t
            ans = max(ans, lastSend + t);          // its reply arrives at lastSend + t
        }
        return ans + 1;                            // idle from the next second
    }
};
// ---- tests ----
int brute(int n, vector<vector<int>>& edges, vector<int>& p) {
    const int INF = 1e9; vector<vector<int>> d(n, vector<int>(n, INF));
    for (int i = 0; i < n; i++) d[i][i] = 0;
    for (auto& e : edges) d[e[0]][e[1]] = d[e[1]][e[0]] = 1;
    for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    int idle = 0;
    for (int i = 1; i < n; i++) {
        int t = 2 * d[i][0], last = 0;
        for (int s = p[i]; s < t; s += p[i]) last = s;   // resend at s if no reply yet
        idle = max(idle, last + t + 1);
    }
    return idle;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{0,1},{1,2}}; vector<int> p{0,2,1}; ok &= Solution().networkBecomesIdle(e, p) == 8; }
    { vector<vector<int>> e{{0,1},{0,2},{1,2}}; vector<int> p{0,10,10}; ok &= Solution().networkBecomesIdle(e, p) == 3; }
    mt19937 rng(3);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 7; vector<vector<int>> e; set<pair<int,int>> seen;
        for (int v = 1; v < n; v++) { int u = rng() % v; e.push_back({u, v}); seen.insert({u, v}); }
        for (int k = 0; k < 3; k++) { int a = rng() % n, b = rng() % n; if (a > b) swap(a, b); if (a != b && !seen.count({a, b})) { seen.insert({a, b}); e.push_back({a, b}); } }
        vector<int> p(n, 0); for (int i = 1; i < n; i++) p[i] = 1 + rng() % 8;
        if (Solution().networkBecomesIdle(e, p) != brute(n, e, p)) ok = false;
    }
    cout << (ok ? "OK 2039" : "FAIL 2039") << "\n";
}
