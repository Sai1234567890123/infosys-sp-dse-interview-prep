// LC 37 Sudoku Solver
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int row[9], col[9], box[9];                  // bit d set = digit d+1 already used
    vector<pair<int, int>> empty;
    bool solve(vector<vector<char>>& b, int idx) {
        if (idx == (int)empty.size()) return true;
        // pick the empty cell with the fewest options (prunes the search a lot)
        int bestI = idx, bestCnt = 10;
        for (int t = idx; t < (int)empty.size(); t++) {
            auto [r, c] = empty[t];
            int cnt = __builtin_popcount(~(row[r] | col[c] | box[r / 3 * 3 + c / 3]) & 0x1FF);
            if (cnt < bestCnt) { bestCnt = cnt; bestI = t; }
        }
        swap(empty[idx], empty[bestI]);
        auto [r, c] = empty[idx];
        int bx = r / 3 * 3 + c / 3;
        int avail = ~(row[r] | col[c] | box[bx]) & 0x1FF;
        while (avail) {
            int bit = avail & -avail; avail -= bit;
            int d = __builtin_ctz(bit);
            row[r] |= bit; col[c] |= bit; box[bx] |= bit; b[r][c] = '1' + d;   // place
            if (solve(b, idx + 1)) return true;
            row[r] ^= bit; col[c] ^= bit; box[bx] ^= bit; b[r][c] = '.';     // undo
        }
        swap(empty[idx], empty[bestI]);
        return false;
    }
public:
    void solveSudoku(vector<vector<char>>& board) {
        memset(row, 0, sizeof row); memset(col, 0, sizeof col); memset(box, 0, sizeof box);
        empty.clear();
        for (int r = 0; r < 9; r++)
            for (int c = 0; c < 9; c++) {
                if (board[r][c] == '.') { empty.push_back({r, c}); continue; }
                int bit = 1 << (board[r][c] - '1');
                row[r] |= bit; col[c] |= bit; box[r / 3 * 3 + c / 3] |= bit;
            }
        solve(board, 0);
    }
};
// ---- tests ----
vector<vector<char>> parse(const vector<string>& rows) { vector<vector<char>> b; for (auto &s : rows) b.push_back(vector<char>(s.begin(), s.end())); return b; }
int main() {
    bool ok = true;
    {
        auto b = parse({"53..7....","6..195...",".98....6.","8...6...3","4..8.3..1","7...2...6",".6....28.","...419..5","....8..79"});
        auto e = parse({"534678912","672195348","198342567","859761423","426853791","713924856","961537284","287419635","345286179"});
        Solution().solveSudoku(b); ok &= b == e;
    }
    {   // a hard puzzle with a unique solution; check the result is a valid completion
        auto b = parse({"8........","..36.....",".7..9.2..",".5...7...","....457..","...1...3.","..1....68","..85...1.",".9....4.."});
        auto orig = b; Solution().solveSudoku(b);
        for (int r = 0; r < 9; r++) { set<char> R, C, B; for (int i = 0; i < 9; i++) { R.insert(b[r][i]); C.insert(b[i][r]); B.insert(b[r / 3 * 3 + i / 3][r % 3 * 3 + i % 3]); }
            ok &= R.size() == 9 && C.size() == 9 && B.size() == 9 && !R.count('.'); }
        for (int r = 0; r < 9; r++) for (int c = 0; c < 9; c++) if (orig[r][c] != '.') ok &= orig[r][c] == b[r][c];
    }
    cout << (ok ? "OK 37" : "FAIL 37") << "\n";
}
