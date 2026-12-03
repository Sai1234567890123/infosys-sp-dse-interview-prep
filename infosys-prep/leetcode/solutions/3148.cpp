// LC 3148 Maximum Difference Score in a Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxScore(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        // a path's score telescopes to (last value - first value), so for each end cell
        // we need the smallest value strictly up-left of it (same row/col allowed, not itself)
        vector<vector<int>> pre(m, vector<int>(n));   // pre[i][j] = min over rectangle (0,0)..(i,j)
        int ans = INT_MIN;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                int best = INT_MAX;                    // min over cells we can come from
                if (i > 0) best = min(best, pre[i - 1][j]);
                if (j > 0) best = min(best, pre[i][j - 1]);
                if (best != INT_MAX) ans = max(ans, grid[i][j] - best);
                pre[i][j] = min(best, grid[i][j]);
            }
        return ans;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g) {   // best[c] = best score of a path starting at c with >= 1 move
    int m = g.size(), n = g[0].size(), ans = INT_MIN; vector<vector<int>> best(m, vector<int>(n, INT_MIN));
    for (int i = m - 1; i >= 0; i--) for (int j = n - 1; j >= 0; j--)
        for (int a = i; a < m; a++) for (int b = j; b < n; b++) {
            if ((a != i && b != j) || (a == i && b == j)) continue;   // one move goes straight down or right
            int s = g[a][b] - g[i][j] + max(0, best[a][b] == INT_MIN ? 0 : best[a][b]);
            best[i][j] = max(best[i][j], s);
        }
    for (auto& row : best) for (int x : row) ans = max(ans, x);
    return ans;
}
int main() {
    bool ok = true;
    vector<vector<vector<int>>> in = {{{9,5,7,3},{8,9,6,1},{6,7,14,3},{2,5,3,1}},{{4,3,2},{3,2,1}}}; vector<int> out = {9,-1};
    for (int i = 0; i < 2; i++) if (Solution().maxScore(in[i]) != out[i]) { ok = false; cout << "FAIL 3148 ex" << i + 1 << "\n"; }
    mt19937 rng(3148);
    for (int it = 0; it < 400 && ok; it++) {
        int m = rng() % 5 + 2, n = rng() % 5 + 2; vector<vector<int>> g(m, vector<int>(n));
        for (auto& row : g) for (auto& x : row) x = rng() % 20 + 1;
        if (Solution().maxScore(g) != brute(g)) { ok = false; cout << "FAIL 3148 brute\n"; }
    }
    if (ok) cout << "OK 3148\n";
}
