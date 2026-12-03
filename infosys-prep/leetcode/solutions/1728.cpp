// LC 1728 Cat and Mouse II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canMouseWin(vector<string>& grid, int catJump, int mouseJump) {
        int R = grid.size(), C = grid[0].size(), N = R * C;
        int mouse0 = 0, cat0 = 0, food = 0;
        for (int i = 0; i < R; i++)
            for (int j = 0; j < C; j++) {
                if (grid[i][j] == 'M') mouse0 = i * C + j;
                if (grid[i][j] == 'C') cat0 = i * C + j;
                if (grid[i][j] == 'F') food = i * C + j;
            }
        // moves[p][who]: cells reachable from p in one turn (staying counts), who 0 = mouse, 1 = cat
        vector<array<vector<int>, 2>> moves(N);
        int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        for (int p = 0; p < N; p++) {
            if (grid[p / C][p % C] == '#') continue;
            for (int who = 0; who < 2; who++) {
                int jump = who == 0 ? mouseJump : catJump;
                moves[p][who].push_back(p);
                for (int d = 0; d < 4; d++)
                    for (int s = 1; s <= jump; s++) {
                        int r = p / C + dr[d] * s, c = p % C + dc[d] * s;
                        if (r < 0 || c < 0 || r >= R || c >= C || grid[r][c] == '#') break;   // cannot pass walls
                        moves[p][who].push_back(r * C + c);
                    }
            }
        }
        // result[m][c][turn]: 0 unknown, 1 mouse wins, 2 cat wins; turn 0 = mouse to move
        vector<array<array<int, 2>, 64>> res(N), deg(N);   // deg = moves not yet known to lose
        queue<array<int, 3>> q;
        for (int m = 0; m < N; m++)
            for (int c = 0; c < N; c++) {
                if (grid[m / C][m % C] == '#' || grid[c / C][c % C] == '#') continue;
                for (int t = 0; t < 2; t++) {
                    deg[m][c][t] = moves[t == 0 ? m : c][t].size();
                    int r = 0;
                    if (m == c || c == food) r = 2;          // caught, or cat ate the food
                    else if (m == food) r = 1;               // mouse got the food
                    if (r) { res[m][c][t] = r; q.push({m, c, t}); }
                }
            }
        // retrograde analysis: walk backwards from decided states
        while (!q.empty()) {
            auto [m, c, t] = q.front(); q.pop();
            int r = res[m][c][t];
            int pt = 1 - t;                               // the player who moved into this state
            int winForPrev = pt == 0 ? 1 : 2;
            const vector<int>& back = moves[pt == 0 ? m : c][pt];   // moves are reversible
            for (int p : back) {
                int pm = pt == 0 ? p : m, pc = pt == 0 ? c : p;
                if (res[pm][pc][pt]) continue;
                if (r == winForPrev) { res[pm][pc][pt] = r; q.push({pm, pc, pt}); }   // one winning move is enough
                else if (--deg[pm][pc][pt] == 0) { res[pm][pc][pt] = r; q.push({pm, pc, pt}); }  // all moves lose
            }
        }
        return res[mouse0][cat0][0] == 1;   // undecided (endless) games count as a cat win
    }
};
// ---- tests ----
// brute: mouse wins within T moves? DP over the number of remaining moves
bool brute(vector<string> g, int cj, int mj) {
    int R = g.size(), C = g[0].size(), N = R * C, M0 = 0, C0 = 0, F = 0;
    for (int i = 0; i < N; i++) { char ch = g[i / C][i % C]; if (ch == 'M') M0 = i; if (ch == 'C') C0 = i; if (ch == 'F') F = i; }
    auto mv = [&](int p, int j) { vector<int> v{p}; int dr[] = {1,-1,0,0}, dc[] = {0,0,1,-1};
        for (int d = 0; d < 4; d++) for (int s = 1; s <= j; s++) { int r = p / C + dr[d] * s, c = p % C + dc[d] * s; if (r < 0 || c < 0 || r >= R || c >= C || g[r][c] == '#') break; v.push_back(r * C + c); }
        return v; };
    // win[m][c][t] for "mouse wins with at most T more moves"
    vector<vector<array<char, 2>>> w(N, vector<array<char, 2>>(N, {0, 0}));
    for (int T = 0; T < 300; T++) {
        auto nw = w;
        for (int m = 0; m < N; m++) for (int c = 0; c < N; c++) {
            if (g[m / C][m % C] == '#' || g[c / C][c % C] == '#') continue;
            for (int t = 0; t < 2; t++) {
                if (m == c || c == F) { nw[m][c][t] = 0; continue; }
                if (m == F) { nw[m][c][t] = 1; continue; }
                if (T == 0) continue;
                if (t == 0) { bool any = false; for (int x : mv(m, mj)) if (w[x][c][1]) any = true; nw[m][c][t] = any; }
                else { bool all = true; for (int x : mv(c, cj)) if (!w[m][x][0]) all = false; nw[m][c][t] = all; }
            }
        }
        w = nw;
    }
    return w[M0][C0][0];
}
int main() {
    bool ok = true;
    { vector<string> g{"####F","#C...","M...."}; if (Solution().canMouseWin(g, 1, 2) != true) ok = false; }
    { vector<string> g{"M.C...F"}; if (Solution().canMouseWin(g, 1, 4) != true) ok = false; }
    { vector<string> g{"M.C...F"}; if (Solution().canMouseWin(g, 1, 3) != false) ok = false; }
    mt19937 rng(83);
    int wins = 0;
    for (int it = 0; it < 250 && ok; it++) {
        int R = 1 + rng() % 3, C = 2 + rng() % 3;
        vector<string> g(R, string(C, '.'));
        for (auto &row : g) for (auto &ch : row) if (rng() % 4 == 0) ch = '#';
        vector<int> cells(R * C); iota(cells.begin(), cells.end(), 0); shuffle(cells.begin(), cells.end(), rng);
        g[cells[0] / C][cells[0] % C] = 'M'; g[cells[1] / C][cells[1] % C] = 'C'; g[cells[2] / C][cells[2] % C] = 'F';
        int cj = 1 + rng() % 3, mj = 1 + rng() % 3;
        bool e = brute(g, cj, mj), r = Solution().canMouseWin(g, cj, mj);
        wins += e;
        if (e != r) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok && wins > 10 ? "OK 1728" : "FAIL 1728") << " " << "\n";
}
