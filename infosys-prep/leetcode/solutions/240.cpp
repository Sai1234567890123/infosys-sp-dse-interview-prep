// LC 240 Search a 2D Matrix II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int m = matrix.size(), n = matrix[0].size();
        int r = 0, c = n - 1;                      // start at the top-right corner
        while (r < m && c >= 0) {
            int v = matrix[r][c];
            if (v == target) return true;
            if (v > target) c--;                   // everything below in this column is even bigger
            else r++;                              // everything left in this row is even smaller
        }
        return false;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<vector<int>> a{{1,4,7,11,15},{2,5,8,12,19},{3,6,9,16,22},{10,13,14,17,24},{18,21,23,26,30}};
    ok &= Solution().searchMatrix(a, 5) == true;
    ok &= Solution().searchMatrix(a, 20) == false;
    mt19937 rng(21);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6; vector<vector<int>> g(m, vector<int>(n));
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) g[i][j] = max(i ? g[i-1][j] : -10, j ? g[i][j-1] : -10) + (int)(rng() % 3);
        int t = (int)(rng() % 40) - 12; bool has = false; for (auto &r : g) for (int x : r) has |= x == t;
        if (Solution().searchMatrix(g, t) != has) ok = false;
    }
    cout << (ok ? "OK 240" : "FAIL 240") << "\n";
}
