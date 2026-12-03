// LC 2258 Escape the Spreading Fire
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int m, n;
    const int INF = INT_MAX;
    vector<vector<int>> fireT;                 // minute at which fire reaches each cell
    int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
    // can we escape if we wait w minutes at (0,0)?
    bool canEscape(vector<vector<int>>& grid, int w) {
        if (w >= fireT[0][0]) return false;    // burned while waiting
        vector<vector<int>> t(m, vector<int>(n, -1));
        queue<pair<int,int>> q; q.push({0, 0}); t[0][0] = w;
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nc < 0 || nr >= m || nc >= n || grid[nr][nc] == 2 || t[nr][nc] != -1) continue;
                int at = t[r][c] + 1;
                if (nr == m - 1 && nc == n - 1) return at <= fireT[nr][nc];   // tie at the safehouse is fine
                if (at >= fireT[nr][nc]) continue;                             // fire gets there first (or same minute)
                t[nr][nc] = at; q.push({nr, nc});
            }
        }
        return false;
    }
public:
    int maximumMinutes(vector<vector<int>>& grid) {
        m = grid.size(); n = grid[0].size();
        // 1) multi-source BFS from every fire cell
        fireT.assign(m, vector<int>(n, INF));
        queue<pair<int,int>> q;
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (grid[i][j] == 1) { fireT[i][j] = 0; q.push({i, j}); }
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nc < 0 || nr >= m || nc >= n || grid[nr][nc] == 2 || fireT[nr][nc] != INF) continue;
                fireT[nr][nc] = fireT[r][c] + 1; q.push({nr, nc});
            }
        }
        // 2) waiting longer never helps, so binary search the largest feasible wait
        if (!canEscape(grid, 0)) return -1;
        if (canEscape(grid, 1000000000)) return 1000000000;
        int lo = 0, hi = 1000000000;           // canEscape(lo) true, canEscape(hi) false
        while (hi - lo > 1) {
            int mid = lo + (hi - lo) / 2;
            if (canEscape(grid, mid)) lo = mid; else hi = mid;
        }
        return lo;
    }
};
// ---- tests ----
int brute(vector<vector<int>> g) {   // literal minute-by-minute simulation for every wait
    int m = g.size(), n = g[0].size(), LIM = m * n + 2;
    auto spread = [&](vector<vector<int>>& f) { auto nf = f; int dr[] = {1,-1,0,0}, dc[] = {0,0,1,-1};
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (f[i][j]) for (int d = 0; d < 4; d++) { int a = i + dr[d], b = j + dc[d]; if (a >= 0 && b >= 0 && a < m && b < n && g[a][b] != 2) nf[a][b] = 1; }
        f = nf; };
    auto sim = [&](int w) {
        vector<vector<int>> f(m, vector<int>(n, 0)); for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) f[i][j] = g[i][j] == 1;
        for (int k = 0; k < w; k++) { spread(f); if (f[0][0]) return false; }
        vector<vector<int>> P(m, vector<int>(n, 0)); P[0][0] = 1;
        for (int step = 0; step < 4 * m * n + 4; step++) {
            vector<vector<int>> NP(m, vector<int>(n, 0)); int dr[] = {1,-1,0,0}, dc[] = {0,0,1,-1}; bool any = false;
            for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (P[i][j]) for (int d = 0; d < 4; d++) { int a = i + dr[d], b = j + dc[d]; if (a >= 0 && b >= 0 && a < m && b < n && g[a][b] != 2 && !f[a][b]) NP[a][b] = 1; }
            if (NP[m - 1][n - 1]) return true;
            spread(f);
            for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) { if (f[i][j]) NP[i][j] = 0; if (NP[i][j]) any = true; }
            if (!any) return false;
            P = NP;
        }
        return false;
    };
    if (sim(LIM)) return 1000000000;
    int best = -1; for (int w = 0; w < LIM; w++) if (sim(w)) best = w;
    return best;
}
int main() {
    bool ok = true;
    vector<vector<vector<int>>> in = {{{0,2,0,0,0,0,0},{0,0,0,2,2,1,0},{0,2,0,0,1,2,0},{0,0,2,2,2,0,2},{0,0,0,0,0,0,0}},{{0,0,0,0},{0,1,2,0},{0,2,0,0}},{{0,0,0},{2,2,0},{1,2,0}}};
    vector<int> out = {3, -1, 1000000000};
    for (int i = 0; i < 3; i++) if (Solution().maximumMinutes(in[i]) != out[i]) { ok = false; cout << "FAIL 2258 ex" << i + 1 << "\n"; }
    mt19937 rng(21);
    for (int t = 0; t < 300 && ok; t++) {
        int m = rng() % 4 + 2, n = rng() % 4 + 2; vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (auto& x : r) { int v = rng() % 10; x = v < 6 ? 0 : (v < 8 ? 2 : 1); }
        g[0][0] = g[m - 1][n - 1] = 0;
        if (Solution().maximumMinutes(g) != brute(g)) { ok = false; cout << "FAIL 2258 brute\n"; }
    }
    if (ok) cout << "OK 2258\n";
}
