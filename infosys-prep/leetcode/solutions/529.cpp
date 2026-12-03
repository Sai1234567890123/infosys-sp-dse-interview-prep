// LC 529 Minesweeper
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<char>> updateBoard(vector<vector<char>>& board, vector<int>& click) {
        int m = board.size(), n = board[0].size();
        int r0 = click[0], c0 = click[1];
        if (board[r0][c0] == 'M') { board[r0][c0] = 'X'; return board; }   // clicked a mine
        queue<pair<int,int>> q; q.push({r0, c0});
        board[r0][c0] = 'B';                       // mark as revealed so it is queued only once
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            int mines = 0;
            for (int dr = -1; dr <= 1; dr++)
                for (int dc = -1; dc <= 1; dc++) {
                    int a = r + dr, b = c + dc;
                    if (a >= 0 && b >= 0 && a < m && b < n && board[a][b] == 'M') mines++;
                }
            if (mines > 0) { board[r][c] = char('0' + mines); continue; }   // digit: stop spreading
            for (int dr = -1; dr <= 1; dr++)         // blank: reveal all unrevealed neighbours
                for (int dc = -1; dc <= 1; dc++) {
                    int a = r + dr, b = c + dc;
                    if (a >= 0 && b >= 0 && a < m && b < n && board[a][b] == 'E') { board[a][b] = 'B'; q.push({a, b}); }
                }
        }
        return board;
    }
};
// ---- tests ----
// brute: the rules written as plain recursion
void rec(vector<vector<char>>& b, int r, int c) {
    int m = b.size(), n = b[0].size(), mines = 0;
    for (int dr = -1; dr <= 1; dr++) for (int dc = -1; dc <= 1; dc++) {
        int a = r + dr, x = c + dc; if (a >= 0 && x >= 0 && a < m && x < n && (b[a][x] == 'M' || b[a][x] == 'X')) mines++; }
    if (mines) { b[r][c] = char('0' + mines); return; }
    b[r][c] = 'B';
    for (int dr = -1; dr <= 1; dr++) for (int dc = -1; dc <= 1; dc++) {
        int a = r + dr, x = c + dc; if (a >= 0 && x >= 0 && a < m && x < n && b[a][x] == 'E') rec(b, a, x); }
}
vector<vector<char>> brute(vector<vector<char>> b, int r, int c) {
    if (b[r][c] == 'M') { b[r][c] = 'X'; return b; }
    rec(b, r, c); return b;
}
int main() {
    bool ok = true;
    auto S = [](vector<string> v) { vector<vector<char>> b; for (auto& s : v) b.push_back(vector<char>(s.begin(), s.end())); return b; };
    { Solution s; auto b = S({"EEEEE","EEMEE","EEEEE","EEEEE"}); vector<int> cl = {3,0};
      if (s.updateBoard(b, cl) != S({"B1E1B","B1M1B","B111B","BBBBB"})) { ok = false; cout << "FAIL 529 ex1\n"; } }
    { Solution s; auto b = S({"B1E1B","B1M1B","B111B","BBBBB"}); vector<int> cl = {1,2};
      if (s.updateBoard(b, cl) != S({"B1E1B","B1X1B","B111B","BBBBB"})) { ok = false; cout << "FAIL 529 ex2\n"; } }
    mt19937 rng(529);
    for (int it = 0; it < 500 && ok; it++) {
        int m = rng() % 7 + 1, n = rng() % 7 + 1; vector<vector<char>> b(m, vector<char>(n));
        for (auto& row : b) for (char& ch : row) ch = rng() % 5 == 0 ? 'M' : 'E';
        int r = rng() % m, c = rng() % n; vector<int> cl = {r, c};
        auto exp = brute(b, r, c); Solution s;
        if (s.updateBoard(b, cl) != exp) { ok = false; cout << "FAIL 529 brute\n"; }
    }
    if (ok) cout << "OK 529\n";
}
