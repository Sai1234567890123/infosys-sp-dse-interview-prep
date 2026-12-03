// LC 861 Score After Flipping Matrix
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int matrixScore(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        // Leading bit is worth more than all lower bits together, so every row should start with 1:
        // flip row i exactly when grid[i][0] == 0. Then each column is flipped independently.
        int score = 0;
        for (int j = 0; j < n; j++) {
            int ones = 0;
            for (int i = 0; i < m; i++) ones += grid[i][j] ^ grid[i][0];   // value after the row flip
            if (j == 0) ones = m;                                          // column 0 is all 1 now
            score += max(ones, m - ones) * (1 << (n - 1 - j));             // flip column if 0s are the majority
        }
        return score;
    }
};
// ---- tests ----
int brute(vector<vector<int>> g) {
    int m = g.size(), n = g[0].size(), best = 0;
    for (int rm = 0; rm < (1 << m); rm++) for (int cm = 0; cm < (1 << n); cm++) {
        int s = 0;
        for (int i = 0; i < m; i++) { int v = 0; for (int j = 0; j < n; j++) v = v * 2 + (g[i][j] ^ (rm >> i & 1) ^ (cm >> j & 1)); s += v; }
        best = max(best, s);
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> g, int want, const char* tag) {
        int r = Solution().matrixScore(g);
        if (r != want) { ok = false; cout << "FAIL 861 " << tag << " got " << r << " want " << want << "\n"; }
    };
    chk({{0,0,1,1},{1,0,1,0},{1,1,0,0}}, 39, "ex1");
    chk({{0}}, 1, "ex2");
    mt19937 rng(29);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5;
        vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (auto& x : r) x = rng() % 2;
        chk(g, brute(g), "brute");
    }
    cout << (ok ? "OK 861" : "FAIL 861") << "\n";
}
