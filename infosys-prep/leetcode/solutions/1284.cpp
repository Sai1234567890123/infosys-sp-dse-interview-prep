// LC 1284 Minimum Number of Flips to Convert Binary Matrix to Zero Matrix
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minFlips(vector<vector<int>>& mat) {
        int m = mat.size(), n = mat[0].size(), cells = m * n;
        int start = 0;
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++)
                if (mat[r][c]) start |= 1 << (r * n + c);
        // effect[i] = bitmask of cells toggled by pressing cell i (itself + 4 neighbours)
        vector<int> effect(cells, 0);
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++) {
                int e = 1 << (r * n + c);
                if (r > 0) e |= 1 << ((r - 1) * n + c);
                if (r + 1 < m) e |= 1 << ((r + 1) * n + c);
                if (c > 0) e |= 1 << (r * n + c - 1);
                if (c + 1 < n) e |= 1 << (r * n + c + 1);
                effect[r * n + c] = e;
            }
        // pressing a cell twice cancels and order does not matter,
        // so an answer is just a SET of cells: try all 2^(m*n) <= 512 sets
        int best = INT_MAX;
        for (int set = 0; set < (1 << cells); set++) {
            int state = start;
            for (int i = 0; i < cells; i++) if (set >> i & 1) state ^= effect[i];
            if (state == 0) best = min(best, __builtin_popcount(set));
        }
        return best == INT_MAX ? -1 : best;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& mat) {   // BFS over all board states
    int m = mat.size(), n = mat[0].size(), s = 0;
    for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) if (mat[r][c]) s |= 1 << (r * n + c);
    vector<int> d(1 << (m * n), -1); d[s] = 0; queue<int> q; q.push(s);
    while (!q.empty()) {
        int u = q.front(); q.pop(); if (u == 0) return d[u];
        for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) {
            int v = u; int dr[5] = {0, 1, -1, 0, 0}, dc[5] = {0, 0, 0, 1, -1};
            for (int k = 0; k < 5; k++) { int a = r + dr[k], b = c + dc[k]; if (a >= 0 && b >= 0 && a < m && b < n) v ^= 1 << (a * n + b); }
            if (d[v] < 0) { d[v] = d[u] + 1; q.push(v); }
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    { vector<vector<int>> a{{0,0},{0,1}}; ok &= Solution().minFlips(a) == 3; }
    { vector<vector<int>> a{{0}}; ok &= Solution().minFlips(a) == 0; }
    { vector<vector<int>> a{{1,0,0},{1,0,0}}; ok &= Solution().minFlips(a) == -1; }
    mt19937 rng(73);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 3, n = 1 + rng() % 3; vector<vector<int>> a(m, vector<int>(n));
        for (auto& r : a) for (auto& x : r) x = rng() % 2;
        if (Solution().minFlips(a) != brute(a)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1284" : "FAIL 1284") << "\n";
}
