// LC 2257 Count Unguarded Cells in the Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countUnguarded(int m, int n, vector<vector<int>>& guards, vector<vector<int>>& walls) {
        // 0 = empty, 1 = guarded, 2 = guard, 3 = wall
        vector<vector<char>> g(m, vector<char>(n, 0));
        for (auto& w : walls) g[w[0]][w[1]] = 3;
        for (auto& q : guards) g[q[0]][q[1]] = 2;
        // sweep each row left->right and right->left, each column top->bottom and bottom->top;
        // "seen" turns on at a guard and off at a wall, marking empty cells in between
        for (int i = 0; i < m; i++) {
            bool seen = false;
            for (int j = 0; j < n; j++) {
                if (g[i][j] >= 2) seen = (g[i][j] == 2);
                else if (seen) g[i][j] = 1;
            }
            seen = false;
            for (int j = n - 1; j >= 0; j--) {
                if (g[i][j] >= 2) seen = (g[i][j] == 2);
                else if (seen) g[i][j] = 1;
            }
        }
        for (int j = 0; j < n; j++) {
            bool seen = false;
            for (int i = 0; i < m; i++) {
                if (g[i][j] >= 2) seen = (g[i][j] == 2);
                else if (seen) g[i][j] = 1;
            }
            seen = false;
            for (int i = m - 1; i >= 0; i--) {
                if (g[i][j] >= 2) seen = (g[i][j] == 2);
                else if (seen) g[i][j] = 1;
            }
        }
        int cnt = 0;
        for (auto& row : g) for (char c : row) cnt += (c == 0);
        return cnt;
    }
};
// ---- tests ----
int brute(int m, int n, vector<vector<int>>& G, vector<vector<int>>& W) {
    vector<vector<int>> g(m, vector<int>(n, 0));
    for (auto& w : W) g[w[0]][w[1]] = 3;
    for (auto& q : G) g[q[0]][q[1]] = 2;
    vector<vector<int>> gd(m, vector<int>(n, 0));
    int dx[] = {0, 0, 1, -1}, dy[] = {1, -1, 0, 0};
    for (auto& q : G) for (int d = 0; d < 4; d++) {
        int x = q[0] + dx[d], y = q[1] + dy[d];
        while (x >= 0 && y >= 0 && x < m && y < n && g[x][y] < 2) { gd[x][y] = 1; x += dx[d]; y += dy[d]; }
    }
    int c = 0;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) c += (g[i][j] == 0 && !gd[i][j]);
    return c;
}
int main() {
    bool ok = true;
    {
        vector<vector<int>> g = {{0,0},{1,1},{2,3}}, w = {{0,1},{2,2},{1,4}};
        if (Solution().countUnguarded(4, 6, g, w) != 7) { ok = false; cout << "FAIL 2257 ex1\n"; }
    }
    {
        vector<vector<int>> g = {{1,1}}, w = {{0,1},{1,0},{2,1},{1,2}};
        if (Solution().countUnguarded(3, 3, g, w) != 4) { ok = false; cout << "FAIL 2257 ex2\n"; }
    }
    mt19937 rng(1);
    for (int t = 0; t < 500 && ok; t++) {
        int m = rng() % 6 + 1, n = rng() % 6 + 1;
        vector<vector<int>> g, w;
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) {
            int r = rng() % 5;
            if (r == 0) g.push_back({i, j}); else if (r == 1) w.push_back({i, j});
        }
        if (brute(m, n, g, w) != Solution().countUnguarded(m, n, g, w)) { ok = false; cout << "FAIL 2257 brute\n"; }
    }
    if (ok) cout << "OK 2257\n";
}
