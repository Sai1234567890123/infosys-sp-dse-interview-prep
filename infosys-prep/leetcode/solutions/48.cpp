// LC 48 Rotate Image
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    void rotate(vector<vector<int>>& matrix) {
        int n = matrix.size();
        // clockwise rotation = transpose, then reverse every row
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                swap(matrix[i][j], matrix[j][i]);
        for (auto& row : matrix) reverse(row.begin(), row.end());
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> m{{1,2,3},{4,5,6},{7,8,9}}; Solution().rotate(m); ok &= m == vector<vector<int>>{{7,4,1},{8,5,2},{9,6,3}}; }
    { vector<vector<int>> m{{5,1,9,11},{2,4,8,10},{13,3,6,7},{15,14,12,16}}; Solution().rotate(m);
      ok &= m == vector<vector<int>>{{15,13,2,5},{14,3,4,1},{12,6,8,9},{16,7,10,11}}; }
    if (!ok) { cout << "FAIL 48 examples\n"; return 0; }
    mt19937 rng(31);
    for (int it = 0; it < 300; it++) {
        int n = 1 + rng() % 7; vector<vector<int>> m(n, vector<int>(n)), e(n, vector<int>(n));
        for (auto &r : m) for (auto &x : r) x = (int)(rng() % 2001) - 1000;
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) e[j][n - 1 - i] = m[i][j];   // row i -> column n-1-i
        Solution().rotate(m);
        if (m != e) { cout << "FAIL 48 brute\n"; return 0; }
    }
    cout << "OK 48\n";
}
