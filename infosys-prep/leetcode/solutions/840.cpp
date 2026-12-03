// LC 840 Magic Squares In Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
    bool magic(const vector<vector<int>>& g, int r, int c) {
        if (g[r + 1][c + 1] != 5) return false;           // the centre of a 1..9 magic square is always 5
        vector<bool> seen(10, false);
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++) {
                int v = g[r + i][c + j];
                if (v < 1 || v > 9 || seen[v]) return false;   // must be distinct 1..9
                seen[v] = true;
            }
        for (int i = 0; i < 3; i++) {                      // every line sums to 45 / 3 = 15
            if (g[r + i][c] + g[r + i][c + 1] + g[r + i][c + 2] != 15) return false;
            if (g[r][c + i] + g[r + 1][c + i] + g[r + 2][c + i] != 15) return false;
        }
        return g[r][c] + g[r + 2][c + 2] == 10 && g[r][c + 2] + g[r + 2][c] == 10;   // diagonals (with centre 5)
    }
public:
    int numMagicSquaresInside(vector<vector<int>>& grid) {
        int R = grid.size(), C = grid[0].size(), cnt = 0;
        for (int r = 0; r + 3 <= R; r++)
            for (int c = 0; c + 3 <= C; c++)
                if (magic(grid, r, c)) cnt++;
        return cnt;
    }
};
// ---- tests ----
// brute: the only 3x3 magic squares on 1..9 are the 8 rotations/reflections of 492/357/816
int brute(const vector<vector<int>>& g) {
    vector<vector<int>> base{{4,9,2},{3,5,7},{8,1,6}};
    set<vector<vector<int>>> all;
    auto rot = [](vector<vector<int>> a) { vector<vector<int>> b(3, vector<int>(3)); for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) b[j][2 - i] = a[i][j]; return b; };
    auto x = base;
    for (int t = 0; t < 4; t++) { all.insert(x); auto y = x; for (auto& row : y) reverse(row.begin(), row.end()); all.insert(y); x = rot(x); }
    int R = g.size(), C = g[0].size(), cnt = 0;
    for (int r = 0; r + 3 <= R; r++) for (int c = 0; c + 3 <= C; c++) {
        vector<vector<int>> s(3, vector<int>(3));
        for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) s[i][j] = g[r + i][c + j];
        cnt += all.count(s);
    }
    return cnt;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> g, int want, const char* tag) {
        int r = Solution().numMagicSquaresInside(g);
        if (r != want) { ok = false; cout << "FAIL 840 " << tag << " got " << r << " want " << want << "\n"; }
    };
    chk({{4,3,8,4},{9,5,1,9},{2,7,6,2}}, 1, "ex1");
    chk({{8}}, 0, "ex2");
    chk({{5,5,5},{5,5,5},{5,5,5}}, 0, "all fives");
    chk({{10,3,5},{1,5,9},{8,7,0}}, 0, "values out of range");
    mt19937 rng(137);
    vector<vector<int>> sq{{4,9,2},{3,5,7},{8,1,6}};
    for (int it = 0; it < 400 && ok; it++) {
        int R = 1 + rng() % 6, C = 1 + rng() % 6;
        vector<vector<int>> g(R, vector<int>(C));
        for (auto& row : g) for (auto& v : row) v = rng() % 16;
        if (R >= 3 && C >= 3 && rng() % 2) {      // plant a (maybe transformed) magic square
            auto s = sq;
            for (int t = rng() % 4; t > 0; t--) { vector<vector<int>> b(3, vector<int>(3)); for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) b[j][2 - i] = s[i][j]; s = b; }
            if (rng() % 2) for (auto& row : s) reverse(row.begin(), row.end());
            int r0 = rng() % (R - 2), c0 = rng() % (C - 2);
            for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) g[r0 + i][c0 + j] = s[i][j];
        }
        chk(g, brute(g), "brute");
    }
    cout << (ok ? "OK 840" : "FAIL 840") << "\n";
}
