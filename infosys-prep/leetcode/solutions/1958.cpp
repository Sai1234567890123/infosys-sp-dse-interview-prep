// LC 1958 Check if Move is Legal
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool checkMove(vector<vector<char>>& board, int rMove, int cMove, char color) {
        char other = (color == 'B') ? 'W' : 'B';
        int dr[8] = {-1,-1,-1,0,0,1,1,1}, dc[8] = {-1,0,1,-1,1,-1,0,1};
        for (int d = 0; d < 8; d++) {
            int r = rMove + dr[d], c = cMove + dc[d], mid = 0;
            // walk over a run of opposite-colour cells
            while (r >= 0 && r < 8 && c >= 0 && c < 8 && board[r][c] == other) {
                r += dr[d]; c += dc[d]; mid++;
            }
            // good line: at least one middle cell, then our own colour closes it
            if (mid >= 1 && r >= 0 && r < 8 && c >= 0 && c < 8 && board[r][c] == color) return true;
        }
        return false;
    }
};
// ---- tests ----
vector<vector<char>> mk(vector<string> v) { vector<vector<char>> b; for (auto &s : v) b.push_back(vector<char>(s.begin(), s.end())); return b; }
int main() {
    bool ok = true;
    auto b1 = mk({"...B....","...W....","...W....","...W....","WBB.WWWB","...B....","...B....","...W...."});
    auto b2 = mk({"........",".B..W...","..W.....","...WB...","........","....BW..","......W.",".......B"});
    ok &= Solution().checkMove(b1, 4, 3, 'B') == true;
    ok &= Solution().checkMove(b2, 4, 4, 'W') == false;
    cout << (ok ? "OK 1958" : "FAIL 1958") << "\n";
}
