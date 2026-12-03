// LC 3341 Find Minimum Time to Reach Last Room I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minTimeToReach(vector<vector<int>>& moveTime) {
        int n = moveTime.size(), m = moveTime[0].size();
        vector<vector<long long>> dist(n, vector<long long>(m, LLONG_MAX));
        priority_queue<tuple<long long,int,int>, vector<tuple<long long,int,int>>, greater<>> pq;
        dist[0][0] = 0; pq.push({0, 0, 0});
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        while (!pq.empty()) {                                     // Dijkstra on arrival times
            auto [t, r, c] = pq.top(); pq.pop();
            if (t > dist[r][c]) continue;                         // outdated entry
            if (r == n - 1 && c == m - 1) return (int)t;
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nc < 0 || nr >= n || nc >= m) continue;
                long long arrive = max(t, (long long)moveTime[nr][nc]) + 1;   // wait until it opens, then 1 s to move
                if (arrive < dist[nr][nc]) { dist[nr][nc] = arrive; pq.push({arrive, nr, nc}); }
            }
        }
        return -1;
    }
};
// ---- tests ----
// brute: repeat relaxation of every cell until nothing changes (Bellman-Ford style)
long long brute(vector<vector<int>>& g) {
    int n = g.size(), m = g[0].size(); vector<vector<long long>> d(n, vector<long long>(m, LLONG_MAX)); d[0][0] = 0;
    bool ch = true;
    while (ch) { ch = false;
        for (int r = 0; r < n; r++) for (int c = 0; c < m; c++) if (d[r][c] != LLONG_MAX) {
            int dr[4] = {1,-1,0,0}, dc[4] = {0,0,1,-1};
            for (int k = 0; k < 4; k++) { int a = r + dr[k], b = c + dc[k]; if (a < 0 || b < 0 || a >= n || b >= m) continue;
                long long t = max(d[r][c], (long long)g[a][b]) + 1; if (t < d[a][b]) { d[a][b] = t; ch = true; } }
        } }
    return d[n - 1][m - 1];
}
int main() {
    bool ok = true;
    auto check = [&](vector<vector<int>> g, long long exp, const char* name) {
        int r = Solution().minTimeToReach(g); if (r != exp) { ok = false; cout << name << " got " << r << " exp " << exp << "\n"; }
    };
    check({{0,4},{4,4}}, 6, "ex1");
    check({{0,0,0},{0,0,0}}, 3, "ex2");
    check({{0,1},{1,2}}, 3, "ex3");
    mt19937 rng(3341);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 4, m = 2 + rng() % 4; vector<vector<int>> g(n, vector<int>(m));
        for (auto& r : g) for (auto& x : r) x = rng() % 15;
        g[0][0] = rng() % 2 ? 0 : g[0][0];
        check(g, brute(g), "brute");
    }
    cout << (ok ? "OK 3341" : "FAIL 3341") << "\n";
}
