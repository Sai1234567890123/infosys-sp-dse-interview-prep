// LC 2768 Number of Black Blocks
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<long long> countBlackBlocks(int m, int n, vector<vector<int>>& coordinates) {
        unordered_map<long long, int> blk;          // top-left corner -> black cells inside
        for (auto& c : coordinates) {
            int x = c[0], y = c[1];
            for (int dx = 0; dx <= 1; dx++)
                for (int dy = 0; dy <= 1; dy++) {   // the (up to 4) blocks containing (x, y)
                    int tx = x - dx, ty = y - dy;
                    if (tx >= 0 && ty >= 0 && tx < m - 1 && ty < n - 1)
                        blk[(long long)tx * n + ty]++;
                }
        }
        vector<long long> res(5, 0);
        for (auto& [k, c] : blk) res[c]++;
        res[0] = (long long)(m - 1) * (n - 1) - blk.size();   // all other blocks are fully white
        return res;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> c1 = {{0,0}}, c2 = {{0,0},{1,1},{0,2}};
    ok &= sol.countBlackBlocks(3, 3, c1) == vector<long long>({3,1,0,0,0});
    ok &= sol.countBlackBlocks(3, 3, c2) == vector<long long>({0,2,2,0,0});
    mt19937 rng(42);
    for (int t = 0; t < 300 && ok; t++) {
        int m = rng() % 5 + 2, n = rng() % 5 + 2; vector<vector<int>> g(m, vector<int>(n)), cs;
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (rng() % 3 == 0) { g[i][j] = 1; cs.push_back({i, j}); }
        vector<long long> exp(5);
        for (int i = 0; i + 1 < m; i++) for (int j = 0; j + 1 < n; j++) exp[g[i][j] + g[i+1][j] + g[i][j+1] + g[i+1][j+1]]++;
        if (sol.countBlackBlocks(m, n, cs) != exp) ok = false;
    }
    puts(ok ? "OK 2768" : "FAIL 2768");
}
