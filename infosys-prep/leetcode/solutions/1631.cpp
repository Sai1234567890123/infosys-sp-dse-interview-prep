// LC 1631 Path With Minimum Effort
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int R = heights.size(), C = heights[0].size();
        // effort[r][c] = smallest possible "max step" on a route from (0,0) to (r,c)
        vector<vector<int>> effort(R, vector<int>(C, INT_MAX));
        priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>, greater<>> pq;
        effort[0][0] = 0; pq.push({0, 0, 0});
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        while (!pq.empty()) {                       // Dijkstra where path cost = max edge, not sum
            auto [e, r, c] = pq.top(); pq.pop();
            if (e > effort[r][c]) continue;
            if (r == R - 1 && c == C - 1) return e;  // first time popped = optimal
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nc < 0 || nr >= R || nc >= C) continue;
                int ne = max(e, abs(heights[nr][nc] - heights[r][c]));
                if (ne < effort[nr][nc]) { effort[nr][nc] = ne; pq.push({ne, nr, nc}); }
            }
        }
        return effort[R - 1][C - 1];
    }
};
// ---- tests ----
int brute(vector<vector<int>>& h) {   // smallest threshold t such that BFS with steps <= t reaches the end
    int R = h.size(), C = h[0].size();
    for (int t = 0;; t++) {
        vector<vector<int>> vis(R, vector<int>(C, 0)); vis[0][0] = 1; queue<pair<int,int>> q; q.push({0, 0});
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
            for (int d = 0; d < 4; d++) { int a = r + dr[d], b = c + dc[d];
                if (a >= 0 && b >= 0 && a < R && b < C && !vis[a][b] && abs(h[a][b] - h[r][c]) <= t) { vis[a][b] = 1; q.push({a, b}); } }
        }
        if (vis[R - 1][C - 1]) return t;
    }
}
int main() {
    bool ok = true;
    { vector<vector<int>> h{{1,2,2},{3,8,2},{5,3,5}}; ok &= Solution().minimumEffortPath(h) == 2; }
    { vector<vector<int>> h{{1,2,3},{3,8,4},{5,3,5}}; ok &= Solution().minimumEffortPath(h) == 1; }
    { vector<vector<int>> h{{1,2,1,1,1},{1,2,1,2,1},{1,2,1,2,1},{1,2,1,2,1},{1,1,1,2,1}}; ok &= Solution().minimumEffortPath(h) == 0; }
    mt19937 rng(59);
    for (int it = 0; it < 300 && ok; it++) {
        int R = 1 + rng() % 5, C = 1 + rng() % 5; vector<vector<int>> h(R, vector<int>(C));
        for (auto& r : h) for (auto& x : r) x = 1 + rng() % 20;
        if (Solution().minimumEffortPath(h) != brute(h)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1631" : "FAIL 1631") << "\n";
}
