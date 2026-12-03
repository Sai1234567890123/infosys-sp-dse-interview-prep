// LC 3568 Minimum Moves to Clean the Classroom
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minMoves(vector<string>& classroom, int energy) {
        int m = classroom.size(), n = classroom[0].size();
        vector<vector<int>> litterId(m, vector<int>(n, -1));
        int L = 0, sr = 0, sc = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                if (classroom[i][j] == 'L') litterId[i][j] = L++;
                if (classroom[i][j] == 'S') { sr = i; sc = j; }
            }
        int full = (1 << L) - 1;
        if (full == 0) return 0;
        // best[cell][mask] = most energy left seen at this (cell, collected set); arriving later
        // (more moves) with no more energy can never help, so such states are pruned
        vector<vector<signed char>> best(m * n, vector<signed char>(1 << L, -1));
        queue<array<int,4>> q;                        // r, c, mask, energy
        q.push({sr, sc, 0, energy});
        best[sr * n + sc][0] = energy;
        int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        for (int moves = 1; !q.empty(); moves++) {    // BFS by number of moves
            for (int sz = q.size(); sz > 0; sz--) {
                auto [r, c, mask, e] = q.front(); q.pop();
                if (e == 0) continue;                 // no energy left to move
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr < 0 || nr >= m || nc < 0 || nc >= n || classroom[nr][nc] == 'X') continue;
                    int ne = classroom[nr][nc] == 'R' ? energy : e - 1;   // reset area refills energy
                    int nm = litterId[nr][nc] >= 0 ? mask | 1 << litterId[nr][nc] : mask;
                    if (nm == full) return moves;
                    if (ne > best[nr * n + nc][nm]) { best[nr * n + nc][nm] = ne; q.push({nr, nc, nm, ne}); }
                }
            }
        }
        return -1;
    }
};
// ---- tests ----
int brute(vector<string>& g, int energy) {
    int m = g.size(), n = g[0].size(), L = 0, sr = 0, sc = 0;
    map<pair<int,int>, int> lid;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) { if (g[i][j] == 'L') lid[{i, j}] = L++; if (g[i][j] == 'S') { sr = i; sc = j; } }
    map<array<int,4>, int> d; queue<array<int,4>> q;
    d[{sr, sc, 0, energy}] = 0; q.push({sr, sc, 0, energy});
    while (!q.empty()) {
        auto s = q.front(); q.pop();
        if (s[2] == (1 << L) - 1) return d[s];
        if (s[3] == 0) continue;
        int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        for (int k = 0; k < 4; k++) {
            int r = s[0] + dr[k], c = s[1] + dc[k];
            if (r < 0 || r >= m || c < 0 || c >= n || g[r][c] == 'X') continue;
            int e = g[r][c] == 'R' ? energy : s[3] - 1;
            int mk = s[2]; if (lid.count({r, c})) mk |= 1 << lid[{r, c}];
            array<int,4> t = {r, c, mk, e};
            if (!d.count(t)) { d[t] = d[s] + 1; q.push(t); }
        }
    }
    return -1;
}
int main() {
    bool good = true;
    auto check = [&](vector<string> g, int e, int exp) {
        int got = Solution().minMoves(g, e);
        if (got != exp) { good = false; printf("FAIL 3568 got %d exp %d\n", got, exp); }
    };
    check({"S.","XL"}, 2, 2);
    check({"LS","RL"}, 4, 3);
    check({"L.S","RXL"}, 3, -1);
    mt19937 rng(48);
    const char opts[] = {'.', '.', '.', 'L', 'R', 'X'};
    for (int t = 0; t < 400 && good; t++) {
        int m = 1 + rng() % 4, n = 1 + rng() % 4;
        if (m * n < 2) n = 2;
        vector<string> g(m, string(n, '.'));
        int Lc = 0;
        for (auto& s : g) for (auto& ch : s) { ch = opts[rng() % 6]; if (ch == 'L' && ++Lc > 5) ch = '.'; }
        g[rng() % m][rng() % n] = 'S';
        int e = 1 + rng() % 6;
        check(g, e, brute(g, e));
    }
    {   // worst case: 20x20, 10 litter, energy 50, runs fast
        vector<string> g(20, string(20, '.'));
        for (int i = 0; i < 10; i++) g[(i * 7) % 20][(i * 13 + 3) % 20] = 'L';
        for (int i = 0; i < 20; i++) g[i][(i * 3) % 20] = 'R';
        g[10][10] = 'S';
        auto t0 = clock(); Solution().minMoves(g, 50);
        if (double(clock() - t0) / CLOCKS_PER_SEC > 2.0) { good = false; puts("FAIL 3568 slow"); }
    }
    if (good) puts("OK 3568");
}
