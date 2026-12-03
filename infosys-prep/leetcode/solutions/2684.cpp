// LC 2684 Maximum Number of Moves in a Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxMoves(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<char> reach(m, 1), nxt(m);            // reach[r]: cell (r, c) reachable from column 0
        for (int c = 0; c + 1 < n; c++) {
            bool any = false;
            for (int r = 0; r < m; r++) {
                nxt[r] = 0;
                for (int d = -1; d <= 1; d++) {      // came from (r+d, c) with a smaller value
                    int pr = r + d;
                    if (pr >= 0 && pr < m && reach[pr] && grid[pr][c] < grid[r][c + 1]) nxt[r] = 1;
                }
                any |= nxt[r];
            }
            if (!any) return c;                      // column c+1 unreachable: c moves made
            swap(reach, nxt);
        }
        return n - 1;
    }
};
// ---- tests ----
int dfs(vector<vector<int>>& g, int r, int c) {
    int best = 0, m = g.size(), n = g[0].size();
    for (int d = -1; d <= 1; d++) {
        int nr = r + d, nc = c + 1;
        if (nr >= 0 && nr < m && nc < n && g[nr][nc] > g[r][c]) best = max(best, 1 + dfs(g, nr, nc));
    }
    return best;
}
int main() {
    bool good = true;
    auto check = [&](vector<vector<int>> g, int exp) {
        int got = Solution().maxMoves(g);
        if (got != exp) { good = false; printf("FAIL 2684 got %d exp %d\n", got, exp); }
    };
    check({{2,4,3,5},{5,4,9,3},{3,4,2,11},{10,9,13,15}}, 3);
    check({{3,2,4},{2,1,9},{1,1,7}}, 0);
    mt19937 rng(48);
    for (int t = 0; t < 400 && good; t++) {
        int m = 2 + rng() % 4, n = 2 + rng() % 5;
        vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (auto& x : r) x = 1 + rng() % 6;
        int exp = 0;
        for (int r = 0; r < m; r++) exp = max(exp, dfs(g, r, 0));
        check(g, exp);
    }
    if (good) puts("OK 2684");
}
