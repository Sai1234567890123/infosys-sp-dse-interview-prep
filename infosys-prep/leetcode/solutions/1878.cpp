// LC 1878 Get Biggest Three Rhombus Sums in a Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> getBiggestThree(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        set<int> top;                                 // up to 3 largest distinct sums
        auto add = [&](int v) {
            top.insert(v);
            if (top.size() > 3) top.erase(top.begin());   // drop the smallest
        };
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++) {
                add(grid[r][c]);                      // area-0 rhombus: a single cell
                // top corner (r,c), "radius" k: corners (r,c) (r+k,c+k) (r+2k,c) (r+k,c-k)
                for (int k = 1; r + 2 * k < m && c - k >= 0 && c + k < n; k++) {
                    int s = 0;
                    for (int t = 0; t < k; t++) {     // walk the 4 edges, each corner counted once
                        s += grid[r + t][c + t];              // top -> right
                        s += grid[r + k + t][c + k - t];      // right -> bottom
                        s += grid[r + 2 * k - t][c - t];      // bottom -> left
                        s += grid[r + k - t][c - k + t];      // left -> top
                    }
                    add(s);
                }
            }
        return vector<int>(top.rbegin(), top.rend()); // descending order
    }
};
// ---- tests ----
vector<int> brute(vector<vector<int>>& g) {   // a rhombus border = cells at Manhattan distance exactly k from a centre
    int m = g.size(), n = g[0].size(); set<int> s;
    for (int cr = 0; cr < m; cr++) for (int cc = 0; cc < n; cc++)
        for (int k = 0; cr - k >= 0 && cr + k < m && cc - k >= 0 && cc + k < n; k++) {
            int t = 0;
            for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) if (abs(r - cr) + abs(c - cc) == k) t += g[r][c];
            s.insert(t);
        }
    vector<int> v(s.rbegin(), s.rend()); if (v.size() > 3) v.resize(3); return v;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> g, vector<int> exp) { auto r = Solution().getBiggestThree(g); if (r != exp) { ok = false; cout << "mismatch\n"; } };
    chk({{3,4,5,1,3},{3,3,4,2,3},{20,30,200,40,10},{1,5,5,4,1},{4,3,2,2,5}}, {228,216,211});
    chk({{1,2,3},{4,5,6},{7,8,9}}, {20,9,8});
    chk({{7,7,7}}, {7});
    mt19937 rng(79);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 7, n = 1 + rng() % 7; vector<vector<int>> g(m, vector<int>(n));
        for (auto &r : g) for (auto &x : r) x = 1 + rng() % 9;
        chk(g, brute(g));
    }
    cout << (ok ? "OK 1878" : "FAIL 1878") << "\n";
}
