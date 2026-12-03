// LC 419 Battleships in a Board
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countBattleships(vector<vector<char>>& board) {
        int m = board.size(), n = board[0].size(), cnt = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                if (board[i][j] != 'X') continue;
                if (i > 0 && board[i-1][j] == 'X') continue;   // not the first cell of a vertical ship
                if (j > 0 && board[i][j-1] == 'X') continue;   // not the first cell of a horizontal ship
                cnt++;                                         // count each ship at its top-left cell
            }
        return cnt;
    }
};
// ---- tests ----
int brute(vector<vector<char>> b) {   // count connected components of X
    int m = b.size(), n = b[0].size(), c = 0;
    function<void(int,int)> dfs = [&](int i, int j) {
        if (i < 0 || j < 0 || i >= m || j >= n || b[i][j] != 'X') return;
        b[i][j] = '.'; dfs(i+1, j); dfs(i-1, j); dfs(i, j+1); dfs(i, j-1); };
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (b[i][j] == 'X') { c++; dfs(i, j); }
    return c;
}
int main() {
    bool ok = true;
    { Solution s; vector<vector<char>> b = {{'X','.','.','X'},{'.','.','.','X'},{'.','.','.','X'}}; if (s.countBattleships(b) != 2) { ok = false; cout << "FAIL 419 ex1\n"; } }
    { Solution s; vector<vector<char>> b = {{'.'}}; if (s.countBattleships(b) != 0) { ok = false; cout << "FAIL 419 ex2\n"; } }
    mt19937 rng(419);
    for (int it = 0; it < 500 && ok; it++) {
        int m = rng() % 7 + 1, n = rng() % 7 + 1; vector<vector<char>> b(m, vector<char>(n, '.'));
        for (int t = 0; t < 8; t++) {   // place straight ships that do not touch others
            int r = rng() % m, c = rng() % n, len = rng() % 4 + 1; bool hor = rng() % 2;
            int r2 = hor ? r : min(m - 1, r + len - 1), c2 = hor ? min(n - 1, c + len - 1) : c; bool fine = true;
            for (int i = r - 1; i <= r2 + 1; i++) for (int j = c - 1; j <= c2 + 1; j++) {
                bool corner = (i == r - 1 || i == r2 + 1) && (j == c - 1 || j == c2 + 1);
                if (!corner && i >= 0 && j >= 0 && i < m && j < n && b[i][j] == 'X') fine = false; }
            if (fine) for (int i = r; i <= r2; i++) for (int j = c; j <= c2; j++) b[i][j] = 'X';
        }
        Solution s; if (s.countBattleships(b) != brute(b)) { ok = false; cout << "FAIL 419 brute\n"; }
    }
    if (ok) cout << "OK 419\n";
}
