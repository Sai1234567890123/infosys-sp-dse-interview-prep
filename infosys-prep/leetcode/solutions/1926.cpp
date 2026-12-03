// LC 1926 Nearest Exit from Entrance in Maze
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int nearestExit(vector<vector<char>>& maze, vector<int>& entrance) {
        int m = maze.size(), n = maze[0].size();
        int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
        vector<vector<int>> dist(m, vector<int>(n, -1));
        queue<pair<int,int>> q;
        q.push({entrance[0], entrance[1]});
        dist[entrance[0]][entrance[1]] = 0;
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= m || nc < 0 || nc >= n) continue;
                if (maze[nr][nc] == '+' || dist[nr][nc] != -1) continue;
                dist[nr][nc] = dist[r][c] + 1;
                // first border cell reached in BFS order is the nearest exit (entrance has dist 0, never re-entered)
                if (nr == 0 || nr == m - 1 || nc == 0 || nc == n - 1) return dist[nr][nc];
                q.push({nr, nc});
            }
        }
        return -1;
    }
};
// ---- tests ----
int brute(vector<vector<char>> g, int er, int ec) {
    // Bellman-Ford style relaxation until nothing changes
    int m = g.size(), n = g[0].size(); const int INF = 1e9;
    vector<vector<int>> d(m, vector<int>(n, INF)); d[er][ec] = 0;
    for (bool ch = true; ch;) {
        ch = false;
        for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) if (g[r][c] == '.' && d[r][c] < INF) {
            int dr[4] = {-1,1,0,0}, dc[4] = {0,0,-1,1};
            for (int k = 0; k < 4; k++) { int a = r + dr[k], b = c + dc[k];
                if (a >= 0 && a < m && b >= 0 && b < n && g[a][b] == '.' && d[a][b] > d[r][c] + 1) { d[a][b] = d[r][c] + 1; ch = true; } }
        }
    }
    int best = INF;
    for (int r = 0; r < m; r++) for (int c = 0; c < n; c++)
        if ((r == 0 || c == 0 || r == m - 1 || c == n - 1) && !(r == er && c == ec) && g[r][c] == '.') best = min(best, d[r][c]);
    return best == INF ? -1 : best;
}
vector<vector<char>> mk(vector<string> v) { vector<vector<char>> g; for (auto& s : v) g.push_back(vector<char>(s.begin(), s.end())); return g; }
int main() {
    bool ok = true;
    { auto g = mk({"++.+", "...+", "+++."}); vector<int> e{1,2}; ok &= Solution().nearestExit(g, e) == 1; }
    { auto g = mk({"+++", "...", "+++"}); vector<int> e{1,0}; ok &= Solution().nearestExit(g, e) == 2; }
    { auto g = mk({".+"}); vector<int> e{0,0}; ok &= Solution().nearestExit(g, e) == -1; }
    mt19937 rng(9);
    for (int it = 0; it < 500 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6; vector<vector<char>> g(m, vector<char>(n));
        for (auto& row : g) for (auto& c : row) c = rng() % 3 == 0 ? '+' : '.';
        int er = rng() % m, ec = rng() % n; g[er][ec] = '.';
        vector<int> e{er, ec};
        if (Solution().nearestExit(g, e) != brute(g, er, ec)) ok = false;
    }
    cout << (ok ? "OK 1926" : "FAIL 1926") << "\n";
}
