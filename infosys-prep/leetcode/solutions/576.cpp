// LC 576 Out of Boundary Paths
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findPaths(int m, int n, int maxMove, int startRow, int startColumn) {
        const int MOD = 1e9 + 7;
        vector<vector<int>> cur(m, vector<int>(n, 0));  // cur[r][c] = ways to be at (r,c) after t moves
        cur[startRow][startColumn] = 1;
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        long long out = 0;
        for (int t = 0; t < maxMove; t++) {
            vector<vector<int>> nxt(m, vector<int>(n, 0));
            for (int r = 0; r < m; r++)
                for (int c = 0; c < n; c++) {
                    if (!cur[r][c]) continue;
                    for (int d = 0; d < 4; d++) {
                        int nr = r + dr[d], nc = c + dc[d];
                        if (nr < 0 || nr >= m || nc < 0 || nc >= n) out = (out + cur[r][c]) % MOD;  // leaves the grid
                        else nxt[nr][nc] = (nxt[nr][nc] + cur[r][c]) % MOD;
                    }
                }
            cur = nxt;
        }
        return (int)out;
    }
};
// ---- tests ----
long long dfs(int m, int n, int k, int r, int c) {
    if (r < 0 || r >= m || c < 0 || c >= n) return 1;
    if (k == 0) return 0;
    return dfs(m, n, k - 1, r + 1, c) + dfs(m, n, k - 1, r - 1, c) + dfs(m, n, k - 1, r, c + 1) + dfs(m, n, k - 1, r, c - 1);
}
int main() {
    bool ok = true;
    ok &= Solution().findPaths(2, 2, 2, 0, 0) == 6;
    ok &= Solution().findPaths(1, 3, 3, 0, 1) == 12;
    mt19937 rng(576);
    for (int it = 0; it < 200 && ok; it++) {
        int m = 1 + rng() % 4, n = 1 + rng() % 4, k = rng() % 8, r = rng() % m, c = rng() % n;
        if (Solution().findPaths(m, n, k, r, c) != dfs(m, n, k, r, c)) ok = false;
    }
    cout << (ok ? "OK 576" : "FAIL 576") << endl;
}
