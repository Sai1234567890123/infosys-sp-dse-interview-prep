// LC 807 Max Increase to Keep City Skyline
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxIncreaseKeepingSkyline(vector<vector<int>>& grid) {
        int n = grid.size();
        vector<int> rowMax(n, 0), colMax(n, 0);    // the skylines seen from the sides and from the front
        for (int r = 0; r < n; r++)
            for (int c = 0; c < n; c++) {
                rowMax[r] = max(rowMax[r], grid[r][c]);
                colMax[c] = max(colMax[c], grid[r][c]);
            }
        int total = 0;
        for (int r = 0; r < n; r++)
            for (int c = 0; c < n; c++)
                total += min(rowMax[r], colMax[c]) - grid[r][c];   // tallest height that changes neither skyline
        return total;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> g{{3,0,8,4},{2,4,5,7},{9,2,6,3},{0,3,1,0}}; ok &= Solution().maxIncreaseKeepingSkyline(g) == 35; }
    { vector<vector<int>> g{{0,0,0},{0,0,0},{0,0,0}}; ok &= Solution().maxIncreaseKeepingSkyline(g) == 0; }
    mt19937 rng(59);
    auto sky = [](const vector<vector<int>>& g) {
        int n = g.size(); vector<int> s(2 * n, 0);
        for (int r = 0; r < n; r++) for (int c = 0; c < n; c++) { s[r] = max(s[r], g[r][c]); s[n + c] = max(s[n + c], g[r][c]); }
        return s;
    };
    for (int it = 0; it < 200 && ok; it++) {
        int n = 2 + rng() % 3; vector<vector<int>> g(n, vector<int>(n)); for (auto& r : g) for (auto& x : r) x = rng() % 8;
        // brute: raise cells one at a time, as high as the skyline allows (greedy cell by cell)
        auto h = g; auto base = sky(g);
        for (int r = 0; r < n; r++) for (int c = 0; c < n; c++) while (true) { h[r][c]++; if (sky(h) != base) { h[r][c]--; break; } }
        int want = 0; for (int r = 0; r < n; r++) for (int c = 0; c < n; c++) want += h[r][c] - g[r][c];
        if (Solution().maxIncreaseKeepingSkyline(g) != want) ok = false;
    }
    cout << (ok ? "OK 807" : "FAIL 807") << "\n";
}
