// LC 794 Valid Tic-Tac-Toe State
#include <bits/stdc++.h>
using namespace std;
class Solution {
    bool wins(const vector<string>& b, char p) {
        for (int i = 0; i < 3; i++) {
            if (b[i][0] == p && b[i][1] == p && b[i][2] == p) return true;   // row
            if (b[0][i] == p && b[1][i] == p && b[2][i] == p) return true;   // column
        }
        return (b[0][0] == p && b[1][1] == p && b[2][2] == p) ||
               (b[0][2] == p && b[1][1] == p && b[2][0] == p);               // diagonals
    }
public:
    bool validTicTacToe(vector<string>& board) {
        int x = 0, o = 0;
        for (auto &row : board) for (char c : row) { x += c == 'X'; o += c == 'O'; }
        if (o > x || x > o + 1) return false;      // X moves first and players alternate
        bool xw = wins(board, 'X'), ow = wins(board, 'O');
        if (xw && x != o + 1) return false;        // X just moved when X won
        if (ow && x != o) return false;            // O just moved when O won (also rules out both winning)
        return true;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<string> b{"O  ","   ","   "}; if (Solution().validTicTacToe(b) != false) ok = false; }
    { vector<string> b{"XOX"," X ","   "}; if (Solution().validTicTacToe(b) != false) ok = false; }
    { vector<string> b{"XOX","O O","XOX"}; if (Solution().validTicTacToe(b) != true) ok = false; }
    // brute: all boards reachable by real play (game stops at a win), compared with all 3^9 boards
    set<string> reach;
    auto win = [](const string& s, char p) {
        int L[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
        for (auto &l : L) if (s[l[0]] == p && s[l[1]] == p && s[l[2]] == p) return true;
        return false;
    };
    function<void(string, char)> play = [&](string s, char p) {
        if (!reach.insert(s).second) return;
        if (win(s, 'X') || win(s, 'O')) return;
        for (int i = 0; i < 9; i++) if (s[i] == ' ') { s[i] = p; play(s, p == 'X' ? 'O' : 'X'); s[i] = ' '; }
    };
    play(string(9, ' '), 'X');
    for (int code = 0; code < 19683 && ok; code++) {
        string s; int c = code; for (int i = 0; i < 9; i++) { s += " XO"[c % 3]; c /= 3; }
        vector<string> b{s.substr(0, 3), s.substr(3, 3), s.substr(6, 3)};
        if (Solution().validTicTacToe(b) != (bool)reach.count(s)) { ok = false; cout << "mismatch " << s << "\n"; }
    }
    cout << (ok ? "OK 794" : "FAIL 794") << "\n";
}
