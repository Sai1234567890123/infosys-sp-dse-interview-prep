// LC 73 Set Matrix Zeroes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    void setZeroes(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        bool firstRowZero = false, firstColZero = false;     // row 0 / col 0 are reused as markers, so remember them first
        for (int c = 0; c < n; c++) if (matrix[0][c] == 0) firstRowZero = true;
        for (int r = 0; r < m; r++) if (matrix[r][0] == 0) firstColZero = true;
        for (int r = 1; r < m; r++)
            for (int c = 1; c < n; c++)
                if (matrix[r][c] == 0) { matrix[r][0] = 0; matrix[0][c] = 0; }   // mark row r and column c
        for (int r = 1; r < m; r++)
            for (int c = 1; c < n; c++)
                if (matrix[r][0] == 0 || matrix[0][c] == 0) matrix[r][c] = 0;
        if (firstRowZero) for (int c = 0; c < n; c++) matrix[0][c] = 0;
        if (firstColZero) for (int r = 0; r < m; r++) matrix[r][0] = 0;
    }
};
// ---- tests ----
vector<vector<int>> brute(vector<vector<int>> a) {
    int m = a.size(), n = a[0].size(); vector<bool> zr(m), zc(n);
    for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) if (a[r][c] == 0) zr[r] = zc[c] = true;
    for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) if (zr[r] || zc[c]) a[r][c] = 0;
    return a;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> a, vector<vector<int>> exp) {
        Solution().setZeroes(a);
        if (a != exp) { ok = false; cout << "FAIL 73\n"; }
    };
    chk({{1,1,1},{1,0,1},{1,1,1}}, {{1,0,1},{0,0,0},{1,0,1}});
    chk({{0,1,2,0},{3,4,5,2},{1,3,1,5}}, {{0,0,0,0},{0,4,5,0},{0,3,1,0}});
    mt19937 rng(137);
    for (int it = 0; it < 500; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6; vector<vector<int>> a(m, vector<int>(n));
        for (auto& row : a) for (auto& x : row) x = (rng() % 5 == 0) ? 0 : (int)(rng() % 7) - 3 + (rng() % 2 ? INT_MIN / 2 : 0);
        chk(a, brute(a));
    }
    cout << (ok ? "OK 73" : "FAIL 73") << "\n";
}
