// LC 3342 Find Minimum Time to Reach Last Room II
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
        while (!pq.empty()) {
            auto [d, r, c] = pq.top(); pq.pop();
            if (d != dist[r][c]) continue;              // stale entry
            if (r == n - 1 && c == m - 1) return (int)d;
            int cost = ((r + c) % 2 == 0) ? 1 : 2;       // step count to (r,c) has parity (r+c)
            for (int k = 0; k < 4; k++) {
                int nr = r + dr[k], nc = c + dc[k];
                if (nr < 0 || nc < 0 || nr >= n || nc >= m) continue;
                long long t = max(d, (long long)moveTime[nr][nc]) + cost;  // wait, then move
                if (t < dist[nr][nc]) { dist[nr][nc] = t; pq.push({t, nr, nc}); }
            }
        }
        return (int)dist[n - 1][m - 1];
    }
};
// ---- tests ----
// brute: time-stepped simulation of reachable (cell, steps parity) states with waiting
int brute(vector<vector<int>>& mt) {
    int n = mt.size(), m = mt[0].size();
    // arrive[t][cell][parity]
    int T = 200;
    vector<vector<array<bool,2>>> at(T + 3, vector<array<bool,2>>(n * m, {false, false}));
    at[0][0][0] = true;
    for (int t = 0; t <= T; t++) {
        for (int cell = 0; cell < n * m; cell++) for (int p = 0; p < 2; p++) if (at[t][cell][p]) {
            int r = cell / m, c = cell % m;
            if (r == n - 1 && c == m - 1) return t;
            at[t + 1][cell][p] = true;               // wait
            int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
            for (int k = 0; k < 4; k++) {
                int nr = r + dr[k], nc = c + dc[k];
                if (nr < 0 || nc < 0 || nr >= n || nc >= m) continue;
                if (t < mt[nr][nc]) continue;
                int nt = t + (p == 0 ? 1 : 2);
                at[nt][nr * m + nc][p ^ 1] = true;
            }
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{0,4},{4,4}}; ok &= Solution().minTimeToReach(g) == 7; }
    { vector<vector<int>> g{{0,0,0,0},{0,0,0,0}}; ok &= Solution().minTimeToReach(g) == 6; }
    { vector<vector<int>> g{{0,1},{1,2}}; ok &= Solution().minTimeToReach(g) == 4; }
    if (!ok) { cout << "FAIL 3342 examples\n"; return 0; }
    mt19937 rng(3);
    for (int it = 0; it < 400; it++) {
        int n = 2 + rng() % 3, m = 2 + rng() % 3;
        vector<vector<int>> g(n, vector<int>(m));
        for (auto &row : g) for (auto &x : row) x = rng() % 15;
        if (Solution().minTimeToReach(g) != brute(g)) { cout << "FAIL 3342 brute\n"; return 0; }
    }
    cout << "OK 3342\n";
}
