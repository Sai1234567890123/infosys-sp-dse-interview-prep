// LC 2132 Stamping the Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool possibleToStamp(vector<vector<int>>& grid, int stampHeight, int stampWidth) {
        int m = grid.size(), n = grid[0].size(), h = stampHeight, w = stampWidth;
        // occ[i][j] = occupied cells in grid[0..i-1][0..j-1]
        vector<vector<int>> occ(m + 1, vector<int>(n + 1, 0));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                occ[i + 1][j + 1] = occ[i][j + 1] + occ[i + 1][j] - occ[i][j] + grid[i][j];
        // Stamping everywhere it fits is never harmful (overlaps are allowed), so place a stamp at
        // every legal top-left corner, recorded with a 2D difference array
        vector<vector<int>> diff(m + 2, vector<int>(n + 2, 0));
        for (int i = 0; i + h <= m; i++)
            for (int j = 0; j + w <= n; j++) {
                int inside = occ[i + h][j + w] - occ[i][j + w] - occ[i + h][j] + occ[i][j];
                if (inside == 0) {
                    diff[i][j]++; diff[i][j + w]--; diff[i + h][j]--; diff[i + h][j + w]++;
                }
            }
        // prefix-sum the difference array = how many stamps cover each cell
        vector<vector<int>> cover(m + 1, vector<int>(n + 1, 0));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                cover[i + 1][j + 1] = cover[i][j + 1] + cover[i + 1][j] - cover[i][j] + diff[i][j];
                if (grid[i][j] == 0 && cover[i + 1][j + 1] == 0) return false;   // empty cell left uncovered
            }
        return true;
    }
};
// ---- tests ----
bool brute(vector<vector<int>>& g, int h, int w) {
    int m = g.size(), n = g[0].size(); vector<vector<int>> cov(m, vector<int>(n, 0));
    for (int i = 0; i + h <= m; i++) for (int j = 0; j + w <= n; j++) {
        bool okk = true; for (int a = i; a < i + h; a++) for (int b = j; b < j + w; b++) if (g[a][b]) okk = false;
        if (okk) for (int a = i; a < i + h; a++) for (int b = j; b < j + w; b++) cov[a][b] = 1;
    }
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (!g[i][j] && !cov[i][j]) return false;
    return true;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{1,0,0,0},{1,0,0,0},{1,0,0,0},{1,0,0,0},{1,0,0,0}}; ok &= Solution().possibleToStamp(g, 4, 3) == true; }
    { vector<vector<int>> g{{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}}; ok &= Solution().possibleToStamp(g, 2, 2) == false; }
    mt19937 rng(151);
    int trues = 0;
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6, h = 1 + rng() % 4, w = 1 + rng() % 4, p = rng() % 40;
        vector<vector<int>> g(m, vector<int>(n)); for (auto& r : g) for (auto& x : r) x = (int)(rng() % 100) < p;
        bool want = brute(g, h, w); trues += want;
        if (Solution().possibleToStamp(g, h, w) != want) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2132" : "FAIL 2132") << " (true cases " << trues << ")\n";
}
