// LC 2713 Maximum Strictly Increasing Cells in a Matrix
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxIncreasingCells(vector<vector<int>>& mat) {
        int m = mat.size(), n = mat[0].size();
        map<int, vector<pair<int, int>>> byVal;          // value -> its cells, visited in increasing order
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) byVal[mat[i][j]].push_back({i, j});
        vector<int> rowBest(m, 0), colBest(n, 0);        // longest path ending in row i / column j so far
        int ans = 0;
        for (auto& [val, cells] : byVal) {
            vector<int> dp;
            // compute the whole group first: equal values must not extend each other
            for (auto [i, j] : cells) dp.push_back(1 + max(rowBest[i], colBest[j]));
            for (int t = 0; t < (int)cells.size(); t++) {
                auto [i, j] = cells[t];
                rowBest[i] = max(rowBest[i], dp[t]);
                colBest[j] = max(colBest[j], dp[t]);
                ans = max(ans, dp[t]);
            }
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<vector<int>> mat) {
    int m = mat.size(), n = mat[0].size();
    vector<int> memo(m * n, 0);
    function<int(int, int)> go = [&](int i, int j) {
        int& r = memo[i * n + j]; if (r) return r;
        r = 1;
        for (int c = 0; c < n; c++) if (mat[i][c] > mat[i][j]) r = max(r, 1 + go(i, c));
        for (int rr = 0; rr < m; rr++) if (mat[rr][j] > mat[i][j]) r = max(r, 1 + go(rr, j));
        return r;
    };
    int best = 0;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) best = max(best, go(i, j));
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> a{{3,1},{3,4}}; ok &= Solution().maxIncreasingCells(a) == 2; }
    { vector<vector<int>> a{{1,1},{1,1}}; ok &= Solution().maxIncreasingCells(a) == 1; }
    { vector<vector<int>> a{{3,1,6},{-9,5,7}}; ok &= Solution().maxIncreasingCells(a) == 4; }
    mt19937 rng(5);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5, V = 1 + rng() % 8;
        vector<vector<int>> a(m, vector<int>(n)); for (auto& r : a) for (auto& x : r) x = (int)(rng() % V) - 3;
        if (Solution().maxIncreasingCells(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 2713" : "FAIL 2713") << "\n";
}
