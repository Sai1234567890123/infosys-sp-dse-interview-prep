// LC 498 Diagonal Traverse
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findDiagonalOrder(vector<vector<int>>& mat) {
        int m = mat.size(), n = mat[0].size();
        vector<int> res;
        for (int d = 0; d <= m + n - 2; d++) {          // cells on diagonal d have i + j == d
            int lo = max(0, d - n + 1), hi = min(d, m - 1);   // valid row range on this diagonal
            if (d % 2 == 0)                             // even: go up-right (row decreasing)
                for (int i = hi; i >= lo; i--) res.push_back(mat[i][d - i]);
            else                                        // odd: go down-left (row increasing)
                for (int i = lo; i <= hi; i++) res.push_back(mat[i][d - i]);
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> a{{1,2,3},{4,5,6},{7,8,9}}; ok &= Solution().findDiagonalOrder(a) == vector<int>{1,2,4,7,5,3,6,8,9}; }
    { vector<vector<int>> a{{1,2},{3,4}}; ok &= Solution().findDiagonalOrder(a) == vector<int>{1,2,3,4}; }
    { vector<vector<int>> a{{1,2,3,4}}; ok &= Solution().findDiagonalOrder(a) == vector<int>{1,2,3,4}; }
    { vector<vector<int>> a{{1},{2},{3}}; ok &= Solution().findDiagonalOrder(a) == vector<int>{1,2,3}; }
    cout << (ok ? "OK 498" : "FAIL 498") << "\n";
}
