// LC 51 N-Queens
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> res;
        vector<string> board(n, string(n, '.'));
        vector<bool> col(n), diag(2 * n - 1), anti(2 * n - 1);   // diag id r-c+n-1, anti id r+c
        function<void(int)> place = [&](int r) {
            if (r == n) { res.push_back(board); return; }
            for (int c = 0; c < n; c++) {
                if (col[c] || diag[r - c + n - 1] || anti[r + c]) continue;   // attacked
                col[c] = diag[r - c + n - 1] = anti[r + c] = true;
                board[r][c] = 'Q';
                place(r + 1);
                board[r][c] = '.';                                          // undo
                col[c] = diag[r - c + n - 1] = anti[r + c] = false;
            }
        };
        place(0);
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto r = Solution().solveNQueens(4); sort(r.begin(), r.end());
    vector<vector<string>> e = {{".Q..","...Q","Q...","..Q."},{"..Q.","Q...","...Q",".Q.."}}; sort(e.begin(), e.end());
    if (r != e) { ok = false; cout << "FAIL 51 ex1\n"; }
    if (Solution().solveNQueens(1) != vector<vector<string>>{{"Q"}}) { ok = false; cout << "FAIL 51 ex2\n"; }
    // brute: every permutation of columns, keep those with no diagonal clash
    for (int n = 1; n <= 8 && ok; n++) {
        vector<int> p(n); iota(p.begin(), p.end(), 0);
        vector<vector<string>> b;
        do {
            bool good = true;
            for (int i = 0; i < n && good; i++) for (int j = i + 1; j < n; j++) if (abs(p[i] - p[j]) == j - i) { good = false; break; }
            if (good) { vector<string> bd(n, string(n, '.')); for (int i = 0; i < n; i++) bd[i][p[i]] = 'Q'; b.push_back(bd); }
        } while (next_permutation(p.begin(), p.end()));
        auto s = Solution().solveNQueens(n); sort(s.begin(), s.end()); sort(b.begin(), b.end());
        if (s != b) { ok = false; cout << "FAIL 51 brute n=" << n << "\n"; }
    }
    if (Solution().solveNQueens(9).size() != 352) { ok = false; cout << "FAIL 51 n=9\n"; }
    if (ok) cout << "OK 51\n";
}
