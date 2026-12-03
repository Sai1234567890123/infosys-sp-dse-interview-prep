// LC 3459 Length of Longest V-Shaped Diagonal Segment
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int n, m;
    vector<vector<int>>* g;
    vector<int> memo;                                     // memo[((i*m + j)*4 + d)*2 + turned]
    const int DR[4] = {1, 1, -1, -1}, DC[4] = {1, -1, -1, 1};   // clockwise order: d -> (d+1)%4 is a right turn
    // Longest segment starting at (i,j) (already matched) moving in direction d; turned = turn already used.
    int go(int i, int j, int d, int turned) {
        int &res = memo[((i * m + j) * 4 + d) * 2 + turned];
        if (res) return res;
        int need = (*g)[i][j] == 2 ? 0 : 2;               // sequence 1,2,0,2,0,...
        int best = 1;
        int a = i + DR[d], b = j + DC[d];                  // keep going straight
        if (a >= 0 && a < n && b >= 0 && b < m && (*g)[a][b] == need) best = max(best, 1 + go(a, b, d, turned));
        if (!turned) {                                     // or make the single clockwise turn here
            int nd = (d + 1) % 4; a = i + DR[nd]; b = j + DC[nd];
            if (a >= 0 && a < n && b >= 0 && b < m && (*g)[a][b] == need) best = max(best, 1 + go(a, b, nd, 1));
        }
        return res = best;
    }
public:
    int lenOfVDiagonal(vector<vector<int>>& grid) {
        n = grid.size(); m = grid[0].size(); g = &grid;
        memo.assign(n * m * 8, 0);
        int ans = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (grid[i][j] == 1)
                    for (int d = 0; d < 4; d++) ans = max(ans, go(i, j, d, 0));
        return ans;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g) {
    int n = g.size(), m = g[0].size(), best = 0; int DR[4] = {1,1,-1,-1}, DC[4] = {1,-1,-1,1};
    auto expect = [](int k) { return k == 0 ? 1 : (k % 2 ? 2 : 0); };
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) if (g[i][j] == 1)
        for (int d = 0; d < 4; d++) for (int turnAt = 0; turnAt <= n + m; turnAt++) {   // turnAt = cells before turning (n+m = never)
            int r = i, c = j, dir = d, len = 1;
            while (true) {
                if (len - 1 == turnAt) dir = (d + 1) % 4;
                int a = r + DR[dir], b = c + DC[dir];
                if (a < 0 || a >= n || b < 0 || b >= m || g[a][b] != expect(len)) break;
                r = a; c = b; len++;
            }
            best = max(best, len);
        }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{2,2,1,2,2},{2,0,2,2,0},{2,0,1,1,0},{1,0,2,2,2},{2,0,0,2,2}}; ok &= Solution().lenOfVDiagonal(g) == 5; }
    { vector<vector<int>> g{{2,2,2,2,2},{2,0,2,2,0},{2,0,1,1,0},{1,0,2,2,2},{2,0,0,2,2}}; ok &= Solution().lenOfVDiagonal(g) == 4; }
    { vector<vector<int>> g{{1,2,2,2,2},{2,2,2,2,0},{2,0,0,0,0},{0,0,2,2,2},{2,0,0,2,0}}; ok &= Solution().lenOfVDiagonal(g) == 5; }
    { vector<vector<int>> g{{1}}; ok &= Solution().lenOfVDiagonal(g) == 1; }
    mt19937 rng(35);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 7, m = 1 + rng() % 7; vector<vector<int>> g(n, vector<int>(m)); for (auto &r : g) for (auto &x : r) x = rng() % 3;
        if (Solution().lenOfVDiagonal(g) != brute(g)) ok = false;
    }
    cout << (ok ? "OK 3459" : "FAIL 3459") << "\n";
}
