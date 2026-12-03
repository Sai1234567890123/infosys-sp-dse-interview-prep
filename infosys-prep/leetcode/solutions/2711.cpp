// LC 2711 Difference of Number of Distinct Values on Diagonals
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> differenceOfDistinctValues(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<vector<int>> ans(m, vector<int>(n, 0));
        // Each diagonal starts in the top row or the left column; handle it as a 1D list of cells.
        for (int s = -(m - 1); s <= n - 1; s++) {            // s = c - r is constant on a diagonal
            int r0 = max(0, -s), c0 = r0 + s;
            int len = min(m - r0, n - c0);
            vector<int> before(len), after(len);
            bitset<51> seen;
            for (int t = 0; t < len; t++) {                   // distinct values strictly above-left
                before[t] = seen.count();
                seen.set(grid[r0 + t][c0 + t]);
            }
            seen.reset();
            for (int t = len - 1; t >= 0; t--) {              // distinct values strictly below-right
                after[t] = seen.count();
                seen.set(grid[r0 + t][c0 + t]);
            }
            for (int t = 0; t < len; t++) ans[r0 + t][c0 + t] = abs(before[t] - after[t]);
        }
        return ans;
    }
};
// ---- tests ----
vector<vector<int>> brute(const vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size(); vector<vector<int>> a(m, vector<int>(n));
    for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) {
        set<int> tl, br;
        for (int k = 1; r - k >= 0 && c - k >= 0; k++) tl.insert(g[r - k][c - k]);
        for (int k = 1; r + k < m && c + k < n; k++) br.insert(g[r + k][c + k]);
        a[r][c] = abs((int)tl.size() - (int)br.size());
    }
    return a;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> g, vector<vector<int>> exp) {
        if (Solution().differenceOfDistinctValues(g) != exp) { ok = false; cout << "FAIL 2711\n"; }
    };
    chk({{1,2,3},{3,1,5},{3,2,1}}, {{1,1,0},{1,0,1},{0,1,1}});
    chk({{1}}, {{0}});
    mt19937 rng(127);
    for (int it = 0; it < 500; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6; vector<vector<int>> g(m, vector<int>(n));
        for (auto& row : g) for (auto& x : row) x = 1 + rng() % (it % 2 ? 3 : 50);
        chk(g, brute(g));
    }
    cout << (ok ? "OK 2711" : "FAIL 2711") << "\n";
}
