// LC 3619 Count Islands With Total Value Divisible by K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countIslands(vector<vector<int>>& grid, int k) {
        int m = grid.size(), n = grid[0].size(), ans = 0;
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                if (grid[i][j] <= 0) continue;
                long long sum = 0;                      // up to 1e5 * 1e6, needs 64-bit
                queue<pair<int,int>> q;
                q.push({i, j});
                sum += grid[i][j]; grid[i][j] = 0;      // mark visited by zeroing
                while (!q.empty()) {
                    auto [r, c] = q.front(); q.pop();
                    for (int d = 0; d < 4; d++) {
                        int nr = r + dr[d], nc = c + dc[d];
                        if (nr < 0 || nr >= m || nc < 0 || nc >= n || grid[nr][nc] <= 0) continue;
                        sum += grid[nr][nc]; grid[nr][nc] = 0;
                        q.push({nr, nc});
                    }
                }
                if (sum % k == 0) ans++;
            }
        return ans;
    }
};
// ---- tests ----
int brute(vector<vector<int>> g, int k) {
    // DSU over cells
    int m = g.size(), n = g[0].size();
    vector<int> p(m * n); iota(p.begin(), p.end(), 0);
    function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (g[i][j] > 0) {
        if (i + 1 < m && g[i+1][j] > 0) p[f(i*n+j)] = f((i+1)*n+j);
        if (j + 1 < n && g[i][j+1] > 0) p[f(i*n+j)] = f(i*n+j+1);
    }
    map<int, long long> s;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (g[i][j] > 0) s[f(i*n+j)] += g[i][j];
    int c = 0; for (auto& [r, v] : s) if (v % k == 0) c++;
    return c;
}
int main() {
    bool ok = true;
    {
        vector<vector<int>> g = {{0,2,1,0,0},{0,5,0,0,5},{0,0,1,0,0},{0,1,4,7,0},{0,2,0,0,8}};
        int got = Solution().countIslands(g, 5);
        if (got != 2) { ok = false; cout << "FAIL 3619 ex1 got " << got << "\n"; }
    }
    {
        vector<vector<int>> g = {{3,0,3,0},{0,3,0,3},{3,0,3,0}};
        int got = Solution().countIslands(g, 3);
        if (got != 6) { ok = false; cout << "FAIL 3619 ex2 got " << got << "\n"; }
    }
    mt19937 rng(3619);
    for (int t = 0; t < 400 && ok; t++) {
        int m = rng() % 5 + 1, n = rng() % 5 + 1, k = rng() % 6 + 1;
        vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (auto& x : r) x = (rng() % 2) ? rng() % 7 : 0;
        int b = brute(g, k), a = Solution().countIslands(g, k);
        if (a != b) { ok = false; cout << "FAIL 3619 random got " << a << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 3619\n";
}
