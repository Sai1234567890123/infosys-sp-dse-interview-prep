// LC 1463 Cherry Pickup II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int cherryPickup(vector<vector<int>>& grid) {
        int R = grid.size(), C = grid[0].size();
        // dp[a][b] = best total when robot 1 is in column a and robot 2 in column b on the current row
        vector<vector<int>> dp(C, vector<int>(C, -1)), nd(C, vector<int>(C));
        dp[0][C - 1] = grid[0][0] + grid[0][C - 1];
        for (int i = 1; i < R; i++) {
            for (auto &row : nd) fill(row.begin(), row.end(), -1);
            for (int a = 0; a < C; a++)
                for (int b = 0; b < C; b++) {
                    if (dp[a][b] < 0) continue;            // unreachable state
                    for (int da = -1; da <= 1; da++)
                        for (int db = -1; db <= 1; db++) {
                            int na = a + da, nb = b + db;
                            if (na < 0 || nb < 0 || na >= C || nb >= C) continue;
                            int gain = grid[i][na] + (na != nb ? grid[i][nb] : 0);   // shared cell counts once
                            nd[na][nb] = max(nd[na][nb], dp[a][b] + gain);
                        }
                }
            swap(dp, nd);
        }
        int best = 0;
        for (auto &row : dp) for (int x : row) best = max(best, x);
        return best;
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& g) {
    int R = g.size(), C = g[0].size(), best = 0;
    function<void(int, int, int, int)> go = [&](int i, int a, int b, int s) {
        s += g[i][a] + (a != b ? g[i][b] : 0);
        if (i == R - 1) { best = max(best, s); return; }
        for (int da = -1; da <= 1; da++) for (int db = -1; db <= 1; db++) {
            int na = a + da, nb = b + db;
            if (na >= 0 && nb >= 0 && na < C && nb < C) go(i + 1, na, nb, s);
        }
    };
    go(0, 0, C - 1, 0);
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{3,1,1},{2,5,1},{1,5,5},{2,1,1}}; if (Solution().cherryPickup(g) != 24) ok = false; }
    { vector<vector<int>> g{{1,0,0,0,0,0,1},{2,0,0,0,0,3,0},{2,0,9,0,0,0,0},{0,3,0,5,4,0,0},{1,0,2,3,0,0,6}}; if (Solution().cherryPickup(g) != 28) ok = false; }
    mt19937 rng(59);
    for (int it = 0; it < 300 && ok; it++) {
        int R = 2 + rng() % 4, C = 2 + rng() % 4;
        vector<vector<int>> g(R, vector<int>(C)); for (auto &r : g) for (auto &x : r) x = rng() % 10;
        if (brute(g) != Solution().cherryPickup(g)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1463" : "FAIL 1463") << "\n";
}
