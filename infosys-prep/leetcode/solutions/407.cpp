// LC 407 Trapping Rain Water II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int trapRainWater(vector<vector<int>>& heightMap) {
        int m = heightMap.size(), n = heightMap[0].size();
        // min-heap of (water level, r, c): always expand from the lowest point of the current wall
        priority_queue<array<int,3>, vector<array<int,3>>, greater<array<int,3>>> pq;
        vector<vector<bool>> seen(m, vector<bool>(n, false));
        for (int r = 0; r < m; r++) for (int c = 0; c < n; c++)
            if (r == 0 || c == 0 || r == m - 1 || c == n - 1) { pq.push({heightMap[r][c], r, c}); seen[r][c] = true; }
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        int water = 0;
        while (!pq.empty()) {
            auto [lvl, r, c] = pq.top(); pq.pop();
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nc < 0 || nr >= m || nc >= n || seen[nr][nc]) continue;
                seen[nr][nc] = true;
                // lvl is the lowest wall around the unseen region, so the neighbour fills up to lvl
                water += max(0, lvl - heightMap[nr][nc]);
                pq.push({max(lvl, heightMap[nr][nc]), nr, nc});
            }
        }
        return water;
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& h) {
    int m = h.size(), n = h[0].size(); vector<vector<int>> W(m, vector<int>(n, 1000));
    for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) if (r == 0 || c == 0 || r == m - 1 || c == n - 1) W[r][c] = h[r][c];
    bool ch = true;
    while (ch) {
        ch = false;
        for (int r = 1; r < m - 1; r++) for (int c = 1; c < n - 1; c++) {
            int nb = min(min(W[r-1][c], W[r+1][c]), min(W[r][c-1], W[r][c+1]));
            int v = max(h[r][c], nb); if (v < W[r][c]) { W[r][c] = v; ch = true; }
        }
    }
    int s = 0; for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) s += W[r][c] - h[r][c];
    return s;
}
int main() {
    bool ok = true;
    { vector<vector<int>> h{{1,4,3,1,3,2},{3,2,1,3,2,4},{2,3,3,2,3,1}}; ok &= Solution().trapRainWater(h) == 4; }
    { vector<vector<int>> h{{3,3,3,3,3},{3,2,2,2,3},{3,2,1,2,3},{3,2,2,2,3},{3,3,3,3,3}}; ok &= Solution().trapRainWater(h) == 10; }
    mt19937 rng(23);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6; vector<vector<int>> h(m, vector<int>(n)); for (auto &r : h) for (auto &x : r) x = rng() % 10;
        if (Solution().trapRainWater(h) != brute(h)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 407" : "FAIL 407") << "\n";
}
