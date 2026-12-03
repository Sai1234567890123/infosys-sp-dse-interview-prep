// LC 289 Game of Life
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    void gameOfLife(vector<vector<int>>& board) {
        int m = board.size(), n = board[0].size();
        // in-place: bit 0 = current state, bit 1 = next state
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                int live = 0;
                for (int di = -1; di <= 1; di++)
                    for (int dj = -1; dj <= 1; dj++) {
                        if (!di && !dj) continue;
                        int a = i + di, b = j + dj;
                        if (a >= 0 && a < m && b >= 0 && b < n) live += board[a][b] & 1;   // read old state only
                    }
                int cur = board[i][j] & 1;
                if ((cur && (live == 2 || live == 3)) || (!cur && live == 3)) board[i][j] |= 2;
            }
        for (auto &row : board) for (int &x : row) x >>= 1;   // move next state into place
    }
};
// ---- tests ----
vector<vector<int>> brute(vector<vector<int>> b) {
    int m = b.size(), n = b[0].size(); auto r = b;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) {
        int c = 0; for (int a = i - 1; a <= i + 1; a++) for (int d = j - 1; d <= j + 1; d++)
            if ((a != i || d != j) && a >= 0 && a < m && d >= 0 && d < n) c += b[a][d];
        r[i][j] = b[i][j] ? (c == 2 || c == 3) : (c == 3);
    }
    return r;
}
int main() {
    bool ok = true;
    { vector<vector<int>> b{{0,1,0},{0,0,1},{1,1,1},{0,0,0}}; Solution().gameOfLife(b); ok &= b == vector<vector<int>>{{0,0,0},{1,0,1},{0,1,1},{0,1,0}}; }
    { vector<vector<int>> b{{1,1},{1,0}}; Solution().gameOfLife(b); ok &= b == vector<vector<int>>{{1,1},{1,1}}; }
    mt19937 rng(289);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6; vector<vector<int>> b(m, vector<int>(n)); for (auto &r : b) for (auto &x : r) x = rng() % 2;
        auto e = brute(b); Solution().gameOfLife(b); if (b != e) { ok = false; cout << "FAIL 289 brute\n"; }
    }
    cout << (ok ? "OK 289" : "FAIL 289") << "\n";
}
