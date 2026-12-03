// LC 2556 Disconnect Path in a Binary Matrix by at Most One Flip
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isPossibleToCutPath(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        // fw[i][j]: reachable from (0,0); bw[i][j]: can reach (m-1,n-1) (moves only down/right)
        vector<vector<char>> fw(m, vector<char>(n, 0)), bw(m, vector<char>(n, 0));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (grid[i][j] && ((i == 0 && j == 0) || (i > 0 && fw[i - 1][j]) || (j > 0 && fw[i][j - 1]))) fw[i][j] = 1;
        for (int i = m - 1; i >= 0; i--)
            for (int j = n - 1; j >= 0; j--)
                if (grid[i][j] && ((i == m - 1 && j == n - 1) || (i + 1 < m && bw[i + 1][j]) || (j + 1 < n && bw[i][j + 1]))) bw[i][j] = 1;
        if (!fw[m - 1][n - 1]) return true;              // already disconnected
        // every path uses exactly one cell on each anti-diagonal i+j = d
        vector<int> cnt(m + n - 1, 0);
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (fw[i][j] && bw[i][j]) cnt[i + j]++;  // cell lies on some full path
        for (int d = 1; d <= m + n - 3; d++)             // skip the start and end diagonals
            if (cnt[d] == 1) return true;                // all paths share this cell: flip it
        return false;
    }
};
// ---- tests ----
bool conn(const vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size(); vector<vector<int>> r(m, vector<int>(n, 0));
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (g[i][j] && ((!i && !j) || (i && r[i-1][j]) || (j && r[i][j-1]))) r[i][j] = 1;
    return r[m-1][n-1];
}
bool brute(vector<vector<int>> g) {
    int m = g.size(), n = g[0].size();
    if (!conn(g)) return true;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) {
        if ((!i && !j) || (i == m - 1 && j == n - 1)) continue;
        g[i][j] ^= 1; bool c = conn(g); g[i][j] ^= 1;
        if (!c) return true;
    }
    return false;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{1,1,1},{1,0,0},{1,1,1}}; ok &= Solution().isPossibleToCutPath(g) == true; }
    { vector<vector<int>> g{{1,1,1},{1,0,1},{1,1,1}}; ok &= Solution().isPossibleToCutPath(g) == false; }
    mt19937 rng(21);
    for (int it = 0; it < 500 && ok; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5;
        vector<vector<int>> g(m, vector<int>(n)); for (auto& r : g) for (auto& x : r) x = rng() % 4 != 0;
        g[0][0] = g[m-1][n-1] = 1;
        if (Solution().isPossibleToCutPath(g) != brute(g)) ok = false;
    }
    cout << (ok ? "OK 2556" : "FAIL 2556") << "\n";
}
