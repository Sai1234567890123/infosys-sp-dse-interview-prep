// LC 1267 Count Servers that Communicate
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countServers(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<int> rowCnt(m, 0), colCnt(n, 0);      // servers per row and per column
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++)
            if (grid[i][j]) { rowCnt[i]++; colCnt[j]++; }
        int ans = 0;
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++)
            if (grid[i][j] && (rowCnt[i] > 1 || colCnt[j] > 1)) ans++;   // shares a row or a column
        return ans;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size(), c = 0;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (g[i][j]) {
        bool talk = false;
        for (int a = 0; a < m; a++) for (int b = 0; b < n; b++) if (g[a][b] && (a != i || b != j) && (a == i || b == j)) talk = true;
        c += talk;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{1,0},{0,1}}; ok &= Solution().countServers(g) == 0; }
    { vector<vector<int>> g{{1,0},{1,1}}; ok &= Solution().countServers(g) == 3; }
    { vector<vector<int>> g{{1,1,0,0},{0,0,1,0},{0,0,1,0},{0,0,0,1}}; ok &= Solution().countServers(g) == 4; }
    if (!ok) { cout << "FAIL 1267 examples\n"; return 0; }
    mt19937 rng(71);
    for (int it = 0; it < 400; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5; vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (auto& x : r) x = rng() % 3 == 0;
        if (Solution().countServers(g) != brute(g)) { cout << "FAIL 1267 brute\n"; return 0; }
    }
    cout << "OK 1267\n";
}
