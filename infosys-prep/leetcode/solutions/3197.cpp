// LC 3197 Find the Minimum Area to Cover All Ones II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<vector<int>> g;
    // area of the bounding box of the 1s inside rows [r1..r2], cols [c1..c2]; 0 if the block has no 1
    int area(int r1, int r2, int c1, int c2) {
        int top = INT_MAX, bot = -1, lef = INT_MAX, rig = -1;
        for (int r = r1; r <= r2; r++)
            for (int c = c1; c <= c2; c++)
                if (g[r][c]) {
                    top = min(top, r); bot = max(bot, r);
                    lef = min(lef, c); rig = max(rig, c);
                }
        return bot < 0 ? 0 : (bot - top + 1) * (rig - lef + 1);
    }
public:
    int minimumSum(vector<vector<int>>& grid) {
        g = grid;
        int m = g.size(), n = g[0].size(), best = INT_MAX;
        // 1) three horizontal strips
        for (int i = 0; i + 2 < m; i++)
            for (int j = i + 1; j + 1 < m; j++)
                best = min(best, area(0, i, 0, n - 1) + area(i + 1, j, 0, n - 1) + area(j + 1, m - 1, 0, n - 1));
        // 2) three vertical strips
        for (int i = 0; i + 2 < n; i++)
            for (int j = i + 1; j + 1 < n; j++)
                best = min(best, area(0, m - 1, 0, i) + area(0, m - 1, i + 1, j) + area(0, m - 1, j + 1, n - 1));
        // 3-6) one full cut, then one side cut again in the other direction
        for (int i = 0; i + 1 < m; i++)          // horizontal cut below row i
            for (int j = 0; j + 1 < n; j++) {    // vertical cut right of column j
                // top whole, bottom split left/right
                best = min(best, area(0, i, 0, n - 1) + area(i + 1, m - 1, 0, j) + area(i + 1, m - 1, j + 1, n - 1));
                // top split left/right, bottom whole
                best = min(best, area(0, i, 0, j) + area(0, i, j + 1, n - 1) + area(i + 1, m - 1, 0, n - 1));
                // left whole, right split top/bottom
                best = min(best, area(0, m - 1, 0, j) + area(0, i, j + 1, n - 1) + area(i + 1, m - 1, j + 1, n - 1));
                // left split top/bottom, right whole
                best = min(best, area(0, i, 0, j) + area(i + 1, m - 1, 0, j) + area(0, m - 1, j + 1, n - 1));
            }
        return best;
    }
};
// ---- tests ----
// brute: every triple of pairwise disjoint rectangles (as cell bitmasks) that covers all 1s
static int brute(const vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size();
    vector<pair<long long,int>> rects;
    for (int r1 = 0; r1 < m; r1++) for (int r2 = r1; r2 < m; r2++)
        for (int c1 = 0; c1 < n; c1++) for (int c2 = c1; c2 < n; c2++) {
            long long mask = 0;
            for (int r = r1; r <= r2; r++) for (int c = c1; c <= c2; c++) mask |= 1LL << (r * n + c);
            rects.push_back({mask, (r2 - r1 + 1) * (c2 - c1 + 1)});
        }
    long long ones = 0;
    for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) if (g[r][c]) ones |= 1LL << (r * n + c);
    int best = INT_MAX, R = rects.size();
    for (int a = 0; a < R; a++)
        for (int b = a + 1; b < R; b++) {
            if (rects[a].first & rects[b].first) continue;
            long long ab = rects[a].first | rects[b].first;
            for (int c = b + 1; c < R; c++) {
                if (ab & rects[c].first) continue;
                if (((ab | rects[c].first) & ones) != ones) continue;
                best = min(best, rects[a].second + rects[b].second + rects[c].second);
            }
        }
    return best;
}
int main() {
    bool ok = true;
    auto check = [&](vector<vector<int>> grid, int exp, const char* name) {
        Solution s;
        int got = s.minimumSum(grid);
        if (got != exp) { ok = false; printf("FAIL 3197 %s got %d expected %d\n", name, got, exp); }
    };
    check({{1,0,1},{1,1,1}}, 5, "ex1");
    check({{1,0,1,0},{0,1,0,1}}, 5, "ex2");
    mt19937 rng(52);
    for (int it = 0; it < 300 && ok; it++) {
        int m = rng() % 4 + 1, n = rng() % 4 + 1;
        if (m * n < 3) { it--; continue; }
        vector<vector<int>> g(m, vector<int>(n));
        int cnt = 0;
        for (auto& row : g) for (auto& x : row) { x = rng() % 3 == 0; cnt += x; }
        if (cnt < 3) { it--; continue; }
        Solution s;
        int got = s.minimumSum(g), exp = brute(g);
        if (got != exp) { ok = false; printf("FAIL 3197 brute got %d expected %d\n", got, exp); }
    }
    if (ok) printf("OK 3197\n");
}
