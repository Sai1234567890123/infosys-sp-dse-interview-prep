// LC 864 Shortest Path to Get All Keys
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int shortestPathAllKeys(vector<string>& grid) {
        int m = grid.size(), n = grid[0].size(), sr = 0, sc = 0, allKeys = 0;
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) {
            char ch = grid[i][j];
            if (ch == '@') { sr = i; sc = j; }
            else if (islower(ch)) allKeys |= 1 << (ch - 'a');
        }
        // BFS over states (row, col, keys held): the same cell with more keys is a different state
        vector<vector<vector<int>>> dist(m, vector<vector<int>>(n, vector<int>(64, -1)));
        queue<array<int,3>> q;
        dist[sr][sc][0] = 0; q.push({sr, sc, 0});
        int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        while (!q.empty()) {
            auto [r, c, keys] = q.front(); q.pop();
            if (keys == allKeys) return dist[r][c][keys];
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nc < 0 || nr >= m || nc >= n) continue;
                char ch = grid[nr][nc];
                if (ch == '#') continue;
                if (isupper(ch) && !(keys >> (ch - 'A') & 1)) continue;   // locked, no key yet
                int nk = islower(ch) ? keys | 1 << (ch - 'a') : keys;     // pick up a key
                if (dist[nr][nc][nk] == -1) { dist[nr][nc][nk] = dist[r][c][keys] + 1; q.push({nr, nc, nk}); }
            }
        }
        return -1;
    }
};
// ---- tests ----
int brute(vector<string>& g) {   // try every order of first key pickups; BFS between them
    int m = g.size(), n = g[0].size(); vector<pair<int,int>> pos(6, {-1, -1}); int sr = 0, sc = 0, k = 0;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) { if (g[i][j] == '@') { sr = i; sc = j; } if (islower(g[i][j])) { pos[g[i][j] - 'a'] = {i, j}; k++; } }
    vector<int> ord(k); iota(ord.begin(), ord.end(), 0); int best = INT_MAX;
    do {
        int r = sr, c = sc, keys = 0, tot = 0; bool okk = true;
        for (int t : ord) {
            vector<vector<int>> d(m, vector<int>(n, -1)); queue<pair<int,int>> q; q.push({r, c}); d[r][c] = 0;
            while (!q.empty()) { auto [a, b] = q.front(); q.pop(); int dr[] = {1,-1,0,0}, dc[] = {0,0,1,-1};
                for (int z = 0; z < 4; z++) { int x = a + dr[z], y = b + dc[z]; if (x < 0 || y < 0 || x >= m || y >= n || d[x][y] >= 0) continue; char ch = g[x][y];
                    if (ch == '#' || (isupper(ch) && !(keys >> (ch - 'A') & 1))) continue;
                    d[x][y] = d[a][b] + 1; q.push({x, y}); } }
            auto [tr, tc] = pos[t]; if (d[tr][tc] < 0) { okk = false; break; }
            tot += d[tr][tc]; r = tr; c = tc; keys |= 1 << t;
        }
        if (okk) best = min(best, tot);
    } while (next_permutation(ord.begin(), ord.end()));
    return best == INT_MAX ? -1 : best;
}
int main() {
    bool ok = true;
    vector<vector<string>> in = {{"@.a..","###.#","b.A.B"},{"@..aA","..B#.","....b"},{"@Aa"}}; vector<int> out = {8,6,-1};
    for (int i = 0; i < 3; i++) if (Solution().shortestPathAllKeys(in[i]) != out[i]) { ok = false; cout << "FAIL 864 ex" << i + 1 << "\n"; }
    mt19937 rng(20);
    for (int t = 0; t < 400 && ok; t++) {
        int m = rng() % 5 + 1, n = rng() % 5 + 1; int k = rng() % 3 + 1; if (m * n < 2 * k + 1) continue;
        vector<string> g(m, string(n, '.')); for (auto& row : g) for (auto& ch : row) if (rng() % 4 == 0) ch = '#';
        vector<int> cells(m * n); iota(cells.begin(), cells.end(), 0); shuffle(cells.begin(), cells.end(), rng);
        g[cells[0] / n][cells[0] % n] = '@';
        for (int i = 0; i < k; i++) { g[cells[1 + 2 * i] / n][cells[1 + 2 * i] % n] = 'a' + i; g[cells[2 + 2 * i] / n][cells[2 + 2 * i] % n] = 'A' + i; }
        if (Solution().shortestPathAllKeys(g) != brute(g)) { ok = false; cout << "FAIL 864 brute\n"; }
    }
    if (ok) cout << "OK 864\n";
}
