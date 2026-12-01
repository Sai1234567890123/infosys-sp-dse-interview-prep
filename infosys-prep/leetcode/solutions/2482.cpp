// LC 2482 Difference Between Ones and Zeros in Row and Column
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> onesMinusZeros(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<int> row(m, 0), col(n, 0);                 // number of ones per row / column
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) { row[i] += grid[i][j]; col[j] += grid[i][j]; }
        vector<vector<int>> diff(m, vector<int>(n));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                // onesRow + onesCol - (n - onesRow) - (m - onesCol)
                diff[i][j] = 2 * row[i] + 2 * col[j] - n - m;
        return diff;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> g{{0,1,1},{1,0,1},{0,0,1}}; ok &= Solution().onesMinusZeros(g) == vector<vector<int>>{{0,0,4},{0,0,4},{-2,-2,2}}; }
    { vector<vector<int>> g{{1,1,1},{1,1,1}}; ok &= Solution().onesMinusZeros(g) == vector<vector<int>>{{5,5,5},{5,5,5}}; }
    cout << (ok ? "OK 2482" : "FAIL 2482") << "\n";
}
