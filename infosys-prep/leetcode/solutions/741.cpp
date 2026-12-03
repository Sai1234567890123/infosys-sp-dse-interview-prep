// LC 741 Cherry Pickup
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int cherryPickup(vector<vector<int>>& grid) {
        int n = grid.size();
        const int NEG = INT_MIN / 2;
        // the round trip = two walkers going (0,0) -> (n-1,n-1) at the same time.
        // after t steps walker A is at (r1, t-r1) and B at (r2, t-r2).
        // dp[r1][r2] = max cherries for the current step t
        vector<vector<int>> dp(n, vector<int>(n, NEG));
        dp[0][0] = grid[0][0];
        for (int t = 1; t <= 2 * (n - 1); t++) {
            vector<vector<int>> nd(n, vector<int>(n, NEG));
            for (int r1 = max(0, t - (n - 1)); r1 <= min(n - 1, t); r1++)
                for (int r2 = max(0, t - (n - 1)); r2 <= min(n - 1, t); r2++) {
                    int c1 = t - r1, c2 = t - r2;
                    if (grid[r1][c1] < 0 || grid[r2][c2] < 0) continue;     // thorn
                    int best = NEG;
                    for (int a = 0; a <= 1; a++) for (int b = 0; b <= 1; b++) { // each walker came from up or left
                        int p1 = r1 - a, p2 = r2 - b;
                        if (p1 >= 0 && p2 >= 0) best = max(best, dp[p1][p2]);
                    }
                    if (best == NEG) continue;
                    // same cell is counted once
                    nd[r1][r2] = best + grid[r1][c1] + (r1 != r2 ? grid[r2][c2] : 0);
                }
            dp = nd;
        }
        return max(0, dp[n - 1][n - 1]);   // no valid path -> 0
    }
};
// ---- tests ----
void paths(int n, int r, int c, vector<pair<int,int>>& cur, vector<vector<pair<int,int>>>& all, vector<vector<int>>& g) {
    if (g[r][c] < 0) return;
    cur.push_back({r, c});
    if (r == n - 1 && c == n - 1) all.push_back(cur);
    else { if (r + 1 < n) paths(n, r + 1, c, cur, all, g); if (c + 1 < n) paths(n, r, c + 1, cur, all, g); }
    cur.pop_back();
}
int brute(vector<vector<int>>& g) {
    int n = g.size(); vector<pair<int,int>> cur; vector<vector<pair<int,int>>> all; paths(n, 0, 0, cur, all, g);
    int best = 0;
    for (auto& a : all) for (auto& b : all) { set<pair<int,int>> s(a.begin(), a.end()); s.insert(b.begin(), b.end());
        int sum = 0; for (auto& p : s) sum += g[p.first][p.second]; best = max(best, sum); }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<vector<int>>> in = {{{0,1,-1},{1,0,-1},{1,1,1}},{{1,1,-1},{1,-1,1},{-1,1,1}}}; vector<int> out = {5,0};
    for (int i = 0; i < 2; i++) if (Solution().cherryPickup(in[i]) != out[i]) { ok = false; cout << "FAIL 741 ex" << i + 1 << "\n"; }
    mt19937 rng(17);
    for (int it = 0; it < 300 && ok; it++) {
        int n = rng() % 4 + 1; vector<vector<int>> g(n, vector<int>(n));
        for (auto& row : g) for (auto& x : row) { int r = rng() % 5; x = r == 0 ? -1 : (r <= 2 ? 1 : 0); }
        g[0][0] = rng() % 2; g[n - 1][n - 1] = rng() % 2;
        if (Solution().cherryPickup(g) != brute(g)) { ok = false; cout << "FAIL 741 brute\n"; }
    }
    if (ok) cout << "OK 741\n";
}
