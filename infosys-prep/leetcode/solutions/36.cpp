// LC 36 Valid Sudoku
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isValidSudoku(vector<vector<char>>& board) {
        int rows[9] = {0}, cols[9] = {0}, boxes[9] = {0};   // bit d set = digit d already seen in that unit
        for (int r = 0; r < 9; r++)
            for (int c = 0; c < 9; c++) {
                if (board[r][c] == '.') continue;
                int bit = 1 << (board[r][c] - '0');
                int b = (r / 3) * 3 + c / 3;                // which 3x3 box
                if ((rows[r] & bit) || (cols[c] & bit) || (boxes[b] & bit)) return false;  // repeat found
                rows[r] |= bit; cols[c] |= bit; boxes[b] |= bit;
            }
        return true;
    }
};
// ---- tests ----
bool brute(const vector<vector<char>>& b) {
    for (int p = 0; p < 81; p++) for (int q = p + 1; q < 81; q++) {
        int r1 = p / 9, c1 = p % 9, r2 = q / 9, c2 = q % 9;
        if (b[r1][c1] == '.' || b[r1][c1] != b[r2][c2]) continue;
        if (r1 == r2 || c1 == c2 || (r1 / 3 == r2 / 3 && c1 / 3 == c2 / 3)) return false;
    }
    return true;
}
vector<vector<char>> parse(const vector<string>& rows) { vector<vector<char>> b; for (auto& s : rows) b.push_back(vector<char>(s.begin(), s.end())); return b; }
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<char>> b, bool exp) {
        if (Solution().isValidSudoku(b) != exp) { ok = false; cout << "FAIL 36\n"; }
    };
    vector<string> ex1 = {"53..7....","6..195...",".98....6.","8...6...3","4..8.3..1","7...2...6",".6....28.","...419..5","....8..79"};
    chk(parse(ex1), true);
    vector<string> ex2 = ex1; ex2[0][0] = '8';
    chk(parse(ex2), false);
    mt19937 rng(131);
    for (int it = 0; it < 500; it++) {
        vector<vector<char>> b(9, vector<char>(9, '.'));
        int fill = 5 + rng() % 25;
        for (int k = 0; k < fill; k++) b[rng() % 9][rng() % 9] = char('1' + rng() % 9);
        chk(b, brute(b));
    }
    cout << (ok ? "OK 36" : "FAIL 36") << "\n";
}
