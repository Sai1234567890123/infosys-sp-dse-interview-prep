// LC 3195 Find the Minimum Area to Cover All Ones I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumArea(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        int top = m, bottom = -1, left = n, right = -1;   // bounding box of all 1s
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (grid[i][j]) {
                    top = min(top, i); bottom = max(bottom, i);
                    left = min(left, j); right = max(right, j);
                }
        return (bottom - top + 1) * (right - left + 1);
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& g) {   // try every rectangle and keep the smallest that holds all 1s
    int m = g.size(), n = g[0].size(), best = INT_MAX, ones = 0;
    for (auto &r : g) for (int x : r) ones += x;
    for (int r1 = 0; r1 < m; r1++) for (int r2 = r1; r2 < m; r2++) for (int c1 = 0; c1 < n; c1++) for (int c2 = c1; c2 < n; c2++) {
        int cnt = 0; for (int i = r1; i <= r2; i++) for (int j = c1; j <= c2; j++) cnt += g[i][j];
        if (cnt == ones) best = min(best, (r2 - r1 + 1) * (c2 - c1 + 1));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{0,1,0},{1,0,1}}; if (Solution().minimumArea(g) != 6) ok = false; }
    { vector<vector<int>> g{{1,0},{0,0}}; if (Solution().minimumArea(g) != 1) ok = false; }
    mt19937 rng(163);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5; vector<vector<int>> g(m, vector<int>(n));
        for (auto &r : g) for (auto &x : r) x = rng() % 5 == 0;
        g[rng() % m][rng() % n] = 1;
        if (brute(g) != Solution().minimumArea(g)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3195" : "FAIL 3195") << "\n";
}
