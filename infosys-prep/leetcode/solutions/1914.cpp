// LC 1914 Cyclically Rotating a Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> rotateGrid(vector<vector<int>>& grid, int k) {
        int m = grid.size(), n = grid[0].size();
        for (int L = 0; L < min(m, n) / 2; L++) {
            // collect the layer's cells in counter-clockwise order starting at its top-left corner
            vector<pair<int, int>> cells;
            int top = L, left = L, bot = m - 1 - L, right = n - 1 - L;
            for (int i = top; i < bot; i++) cells.push_back({i, left});        // down the left side
            for (int j = left; j < right; j++) cells.push_back({bot, j});      // along the bottom
            for (int i = bot; i > top; i--) cells.push_back({i, right});       // up the right side
            for (int j = right; j > left; j--) cells.push_back({top, j});      // back along the top
            int len = cells.size(), r = k % len;   // k can be 1e9: only k mod length matters
            vector<int> vals(len);
            for (int t = 0; t < len; t++) vals[t] = grid[cells[t].first][cells[t].second];
            // one counter-clockwise step moves each value to the next cell in this order
            for (int t = 0; t < len; t++) grid[cells[(t + r) % len].first][cells[(t + r) % len].second] = vals[t];
        }
        return grid;
    }
};
// ---- tests ----
vector<vector<int>> brute(vector<vector<int>> g, int k) {
    int m = g.size(), n = g[0].size();
    while (k--) {
        auto h = g;
        for (int L = 0; L < min(m, n) / 2; L++) {
            int t = L, l = L, b = m - 1 - L, r = n - 1 - L;
            for (int j = l + 1; j <= r; j++) h[t][j - 1] = g[t][j];   // top row shifts left
            for (int j = l; j < r; j++) h[b][j + 1] = g[b][j];        // bottom row shifts right
            for (int i = t; i < b; i++) h[i + 1][l] = g[i][l];        // left col shifts down
            for (int i = t + 1; i <= b; i++) h[i - 1][r] = g[i][r];   // right col shifts up
        }
        g = h;
    }
    return g;
}
int main() {
    bool ok = true;
    vector<vector<int>> a = {{40,10},{30,20}}, b = {{1,2,3,4},{5,6,7,8},{9,10,11,12},{13,14,15,16}};
    if (Solution().rotateGrid(a, 1) != vector<vector<int>>{{10,20},{40,30}}) { ok = false; cout << "FAIL 1914 ex1\n"; }
    if (Solution().rotateGrid(b, 2) != vector<vector<int>>{{3,4,8,12},{2,11,10,16},{1,7,6,15},{5,9,13,14}}) { ok = false; cout << "FAIL 1914 ex2\n"; }
    mt19937 rng(18);
    for (int t = 0; t < 300 && ok; t++) {
        int m = 2 * (rng() % 3 + 1), n = 2 * (rng() % 3 + 1), k = rng() % 30 + 1;
        vector<vector<int>> g(m, vector<int>(n)); int c = 1; for (auto& row : g) for (auto& x : row) x = c++;
        auto e = brute(g, k);
        if (e != Solution().rotateGrid(g, k)) { ok = false; cout << "FAIL 1914 brute\n"; }
    }
    if (ok) cout << "OK 1914\n";
}
