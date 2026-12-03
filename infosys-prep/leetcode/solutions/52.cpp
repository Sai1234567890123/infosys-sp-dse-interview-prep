// LC 52 N-Queens II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int n, count = 0;
    // place one queen per row; cols/d1/d2 mark attacked columns and diagonals
    void place(int row, int cols, int d1, int d2) {
        if (row == n) { count++; return; }
        int freeMask = ~(cols | d1 | d2) & ((1 << n) - 1);
        while (freeMask) {
            int bit = freeMask & -freeMask;   // lowest free column
            freeMask -= bit;
            // diagonals shift by one column when moving to the next row
            place(row + 1, cols | bit, (d1 | bit) << 1, (d2 | bit) >> 1);
        }
    }
public:
    int totalNQueens(int n) {
        this->n = n; count = 0;
        place(0, 0, 0, 0);
        return count;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().totalNQueens(4) == 2;
    ok &= Solution().totalNQueens(1) == 1;
    int known[10] = {0, 1, 0, 0, 2, 10, 4, 40, 92, 352};   // OEIS A000170
    for (int n = 1; n <= 9; n++) ok &= Solution().totalNQueens(n) == known[n];
    cout << (ok ? "OK 52" : "FAIL 52") << "\n";
}
