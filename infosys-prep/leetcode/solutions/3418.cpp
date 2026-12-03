// LC 3418 Maximum Amount of Money Robot Can Earn
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumAmount(vector<vector<int>>& coins) {
        int m = coins.size(), n = coins[0].size();
        const int NEG = INT_MIN / 2;
        // dp[i][j][k] = best total on reaching (i, j) having neutralized k robbers so far
        vector<vector<array<int,3>>> dp(m, vector<array<int,3>>(n, {NEG, NEG, NEG}));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                int v = coins[i][j];
                for (int k = 0; k < 3; k++) {
                    int prev;                              // best way to arrive here with k uses
                    if (i == 0 && j == 0) prev = (k == 0 ? 0 : NEG);
                    else prev = max(i ? dp[i - 1][j][k] : NEG, j ? dp[i][j - 1][k] : NEG);
                    int prevLess = NEG;                    // arrive with k-1 uses, use one here
                    if (k > 0) {
                        if (i == 0 && j == 0) prevLess = (k == 1 ? 0 : NEG);
                        else prevLess = max(i ? dp[i - 1][j][k - 1] : NEG, j ? dp[i][j - 1][k - 1] : NEG);
                    }
                    int best = NEG;
                    if (prev > NEG) best = prev + v;                     // take the cell as is
                    if (v < 0 && prevLess > NEG) best = max(best, prevLess);  // neutralize this robber
                    dp[i][j][k] = best;
                }
            }
        return *max_element(dp[m - 1][n - 1].begin(), dp[m - 1][n - 1].end());
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g) {   // every right/down path; neutralize its two most negative cells
    int m = g.size(), n = g[0].size(), best = INT_MIN;
    for (int mask = 0; mask < (1 << (m + n - 2)); mask++) {
        if (__builtin_popcount(mask) != m - 1) continue;
        int r = 0, c = 0; vector<int> vals = {g[0][0]};
        for (int s = 0; s < m + n - 2; s++) { if (mask >> s & 1) r++; else c++; vals.push_back(g[r][c]); }
        sort(vals.begin(), vals.end()); int sum = 0;
        for (size_t i = 0; i < vals.size(); i++) sum += (i < 2 && vals[i] < 0) ? 0 : vals[i];
        best = max(best, sum);
    }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<vector<int>>> in = {{{0,1,-1},{1,-2,3},{2,-3,4}},{{10,10,10},{10,10,10}}}; vector<int> out = {8,40};
    for (int i = 0; i < 2; i++) if (Solution().maximumAmount(in[i]) != out[i]) { ok = false; cout << "FAIL 3418 ex" << i + 1 << "\n"; }
    mt19937 rng(3418);
    for (int it = 0; it < 400 && ok; it++) {
        int m = rng() % 5 + 1, n = rng() % 5 + 1; vector<vector<int>> g(m, vector<int>(n));
        for (auto& row : g) for (auto& x : row) x = (int)(rng() % 21) - 10;
        if (Solution().maximumAmount(g) != brute(g)) { ok = false; cout << "FAIL 3418 brute\n"; }
    }
    if (ok) cout << "OK 3418\n";
}
