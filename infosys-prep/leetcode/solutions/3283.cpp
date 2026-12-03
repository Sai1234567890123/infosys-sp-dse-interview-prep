// LC 3283 Maximum Number of Moves to Kill All Pawns
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxMoves(int kx, int ky, vector<vector<int>>& positions) {
        int p = positions.size();
        vector<pair<int, int>> pts;                      // 0..p-1 = pawns, p = knight start
        for (auto& q : positions) pts.push_back({q[0], q[1]});
        pts.push_back({kx, ky});
        // knight distance from every point to every pawn: one BFS per point on the 50x50 board
        int dx[8] = {1, 1, -1, -1, 2, 2, -2, -2}, dy[8] = {2, -2, 2, -2, 1, -1, 1, -1};
        vector<vector<int>> dist(p + 1, vector<int>(p));
        for (int a = 0; a <= p; a++) {
            vector<int> d(2500, -1);
            queue<int> q;
            d[pts[a].first * 50 + pts[a].second] = 0;
            q.push(pts[a].first * 50 + pts[a].second);
            while (!q.empty()) {
                int c = q.front(); q.pop();
                int x = c / 50, y = c % 50;
                for (int k = 0; k < 8; k++) {
                    int nx = x + dx[k], ny = y + dy[k];
                    if (nx < 0 || nx >= 50 || ny < 0 || ny >= 50 || d[nx * 50 + ny] >= 0) continue;
                    d[nx * 50 + ny] = d[c] + 1;
                    q.push(nx * 50 + ny);
                }
            }
            for (int b = 0; b < p; b++) dist[a][b] = d[pts[b].first * 50 + pts[b].second];
        }
        // dp[cur][mask] = total moves still to come, knight on point cur, mask = pawns left
        int full = (1 << p) - 1;
        vector<vector<int>> dp(p + 1, vector<int>(1 << p, 0));
        for (int mask = 1; mask <= full; mask++) {      // smaller masks are finished first
            bool alice = (p - __builtin_popcount(mask)) % 2 == 0;   // even number taken -> Alice to move
            for (int cur = 0; cur <= p; cur++) {
                int best = alice ? INT_MIN : INT_MAX;
                for (int i = 0; i < p; i++) {
                    if (!(mask >> i & 1)) continue;
                    int val = dist[cur][i] + dp[i][mask ^ (1 << i)];
                    best = alice ? max(best, val) : min(best, val);   // Alice maximises, Bob minimises
                }
                dp[cur][mask] = best;
            }
        }
        return dp[p][full];
    }
};
// ---- tests ----
int kd(int x1, int y1, int x2, int y2) {   // independent BFS for one pair
    vector<vector<int>> d(50, vector<int>(50, -1)); deque<pair<int,int>> q; q.push_back({x1, y1}); d[x1][y1] = 0;
    while (!q.empty()) { auto [x, y] = q.front(); q.pop_front(); if (x == x2 && y == y2) return d[x][y];
        for (int a : {-2,-1,1,2}) for (int b : {-2,-1,1,2}) if (abs(a) != abs(b)) { int nx = x + a, ny = y + b; if (nx >= 0 && nx < 50 && ny >= 0 && ny < 50 && d[nx][ny] < 0) { d[nx][ny] = d[x][y] + 1; q.push_back({nx, ny}); } } }
    return -1;
}
int game(int x, int y, vector<pair<int,int>> left, bool alice) {   // plain minimax, no memo
    if (left.empty()) return 0;
    int best = alice ? INT_MIN : INT_MAX;
    for (size_t i = 0; i < left.size(); i++) {
        auto rest = left; rest.erase(rest.begin() + i);
        int v = kd(x, y, left[i].first, left[i].second) + game(left[i].first, left[i].second, rest, !alice);
        best = alice ? max(best, v) : min(best, v);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> p{{0,0}}; ok &= Solution().maxMoves(1, 1, p) == 4; }
    { vector<vector<int>> p{{1,1},{2,2},{3,3}}; ok &= Solution().maxMoves(0, 2, p) == 8; }
    { vector<vector<int>> p{{1,2},{2,4}}; ok &= Solution().maxMoves(0, 0, p) == 3; }
    mt19937 rng(20);
    for (int it = 0; it < 200 && ok; it++) {
        int cnt = 1 + rng() % 4; set<pair<int,int>> s; int kx = rng() % 50, ky = rng() % 50;
        while ((int)s.size() < cnt) { int x = rng() % 50, y = rng() % 50; if (x != kx || y != ky) s.insert({x, y}); }
        vector<vector<int>> p; vector<pair<int,int>> l; for (auto [x, y] : s) { p.push_back({x, y}); l.push_back({x, y}); }
        if (Solution().maxMoves(kx, ky, p) != game(kx, ky, l, true)) ok = false;
    }
    { vector<vector<int>> p; for (int i = 0; i < 15; i++) p.push_back({i * 3, 49 - i * 3}); ok &= Solution().maxMoves(0, 0, p) > 0; }  // max size runs fast
    cout << (ok ? "OK 3283" : "FAIL 3283") << "\n";
}
