// LC 2087 Minimum Cost Homecoming of a Robot in a Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minCost(vector<int>& startPos, vector<int>& homePos, vector<int>& rowCosts, vector<int>& colCosts) {
        // every path must enter each row strictly between start and home (inclusive of home) at least once,
        // and the straight path enters each exactly once; costs are >= 0 so detours never help
        int cost = 0;
        int r = startPos[0], hr = homePos[0], c = startPos[1], hc = homePos[1];
        int dr = hr > r ? 1 : -1, dc = hc > c ? 1 : -1;
        while (r != hr) { r += dr; cost += rowCosts[r]; }
        while (c != hc) { c += dc; cost += colCosts[c]; }
        return cost;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> s, vector<int> h, vector<int> rc, vector<int> cc, int exp) { int r = Solution().minCost(s, h, rc, cc); if (r != exp) { ok = false; printf("FAIL 2087 got %d exp %d\n", r, exp); } };
    chk({1,0}, {2,3}, {5,4,3}, {8,2,6,7}, 18); chk({0,0}, {0,0}, {5}, {26}, 0);
    mt19937 rng(14);
    for (int t = 0; t < 300; t++) {   // brute: Dijkstra on the grid
        int m = rng() % 5 + 1, n = rng() % 5 + 1; vector<int> rc(m), cc(n); for (auto& x : rc) x = rng() % 10; for (auto& x : cc) x = rng() % 10;
        vector<int> s = {(int)(rng() % m), (int)(rng() % n)}, h = {(int)(rng() % m), (int)(rng() % n)};
        vector<vector<int>> d(m, vector<int>(n, INT_MAX)); priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>, greater<>> pq;
        d[s[0]][s[1]] = 0; pq.push({0, s[0], s[1]});
        while (!pq.empty()) { auto [dd, x, y] = pq.top(); pq.pop(); if (dd > d[x][y]) continue;
            int dx[] = {1,-1,0,0}, dy[] = {0,0,1,-1};
            for (int k = 0; k < 4; k++) { int a = x + dx[k], b = y + dy[k]; if (a < 0 || b < 0 || a >= m || b >= n) continue;
                int w = k < 2 ? rc[a] : cc[b]; if (dd + w < d[a][b]) { d[a][b] = dd + w; pq.push({d[a][b], a, b}); } } }
        chk(s, h, rc, cc, d[h[0]][h[1]]);
    }
    if (ok) puts("OK 2087");
}
