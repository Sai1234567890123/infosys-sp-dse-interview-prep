// LC 2088 Count Fertile Pyramids in a Land
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // h[r][c] = tallest pyramid with apex (r,c) growing downward; it contributes h-1 plots (heights 2..h).
    int countDown(vector<vector<int>>& g) {
        int m = g.size(), n = g[0].size(), total = 0;
        vector<vector<int>> h(m, vector<int>(n, 0));
        for (int r = m - 1; r >= 0; r--)
            for (int c = 0; c < n; c++) {
                if (!g[r][c]) continue;
                if (r == m - 1 || c == 0 || c == n - 1) h[r][c] = 1;        // no room for a wider row below
                else h[r][c] = 1 + min({h[r+1][c-1], h[r+1][c], h[r+1][c+1]});
                total += h[r][c] - 1;
            }
        return total;
    }
public:
    int countPyramids(vector<vector<int>>& grid) {
        vector<vector<int>> flipped(grid.rbegin(), grid.rend());           // inverse pyramids = pyramids of the upside-down grid
        return countDown(grid) + countDown(flipped);
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size(), cnt = 0;
    for (int dir = -1; dir <= 1; dir += 2)
        for (int r = 0; r < m; r++) for (int c = 0; c < n; c++)
            for (int h = 2; ; h++) {
                bool fits = true, all = true;
                for (int k = 0; k < h; k++) {
                    int rr = r + dir * k; if (rr < 0 || rr >= m || c - k < 0 || c + k >= n) { fits = false; break; }
                    for (int cc = c - k; cc <= c + k; cc++) all &= g[rr][cc] == 1;
                }
                if (!fits) break;
                if (all) cnt++;
            }
    return cnt;
}
int main() {
    bool ok = true;
    vector<vector<int>> g1{{0,1,1,0},{1,1,1,1}}, g2{{1,1,1},{1,1,1}}, g3{{1,1,1,1,0},{1,1,1,1,1},{1,1,1,1,1},{0,1,0,0,1}};
    ok &= Solution().countPyramids(g1) == 2;
    ok &= Solution().countPyramids(g2) == 2;
    ok &= Solution().countPyramids(g3) == 13;
    mt19937 rng(6);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 7; vector<vector<int>> g(m, vector<int>(n));
        for (auto &r : g) for (auto &x : r) x = rng() % 5 != 0;
        if (Solution().countPyramids(g) != brute(g)) ok = false;
    }
    cout << (ok ? "OK 2088" : "FAIL 2088") << "\n";
}
