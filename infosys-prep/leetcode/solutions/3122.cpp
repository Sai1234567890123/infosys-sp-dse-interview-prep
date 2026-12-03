// LC 3122 Minimum Number of Operations to Satisfy Conditions
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumOperations(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        // every column must become one constant value, neighbouring columns must differ
        // dp[v] = min ops for columns 0..j when column j is set to value v (0..9 is enough)
        vector<int> dp(10, 0);
        for (int j = 0; j < n; j++) {
            int cnt[10] = {0};
            for (int i = 0; i < m; i++) cnt[grid[i][j]]++;
            vector<int> nd(10, INT_MAX);
            for (int v = 0; v < 10; v++) {
                int prevBest = (j == 0) ? 0 : INT_MAX;
                if (j > 0) for (int u = 0; u < 10; u++) if (u != v) prevBest = min(prevBest, dp[u]);
                nd[v] = prevBest + (m - cnt[v]);          // cells in column j that are not v must change
            }
            dp = nd;
        }
        return *min_element(dp.begin(), dp.end());
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g) {   // try every value 0..10 for every column
    int m = g.size(), n = g[0].size(), best = INT_MAX; vector<int> val(n, 0);
    while (true) {
        bool good = true; for (int j = 1; j < n; j++) if (val[j] == val[j - 1]) good = false;
        if (good) { int c = 0; for (int j = 0; j < n; j++) for (int i = 0; i < m; i++) c += g[i][j] != val[j]; best = min(best, c); }
        int p = 0; while (p < n && ++val[p] == 11) val[p++] = 0;
        if (p == n) break;
    }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<vector<int>>> in = {{{1,0,2},{1,0,2}},{{1,1,1},{0,0,0}},{{1},{2},{3}}}; vector<int> out = {0,3,2};
    for (int i = 0; i < 3; i++) if (Solution().minimumOperations(in[i]) != out[i]) { ok = false; cout << "FAIL 3122 ex" << i + 1 << "\n"; }
    mt19937 rng(3122);
    for (int it = 0; it < 300 && ok; it++) {
        int m = rng() % 4 + 1, n = rng() % 4 + 1, V = rng() % 10 + 1; vector<vector<int>> g(m, vector<int>(n));
        for (auto& row : g) for (auto& x : row) x = rng() % V;
        if (Solution().minimumOperations(g) != brute(g)) { ok = false; cout << "FAIL 3122 brute\n"; }
    }
    if (ok) cout << "OK 3122\n";
}
