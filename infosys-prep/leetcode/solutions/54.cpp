// LC 54 Spiral Matrix
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        int top = 0, bottom = matrix.size() - 1, left = 0, right = matrix[0].size() - 1;
        vector<int> res;
        while (top <= bottom && left <= right) {
            for (int j = left; j <= right; j++) res.push_back(matrix[top][j]);        // top row, left -> right
            top++;
            for (int i = top; i <= bottom; i++) res.push_back(matrix[i][right]);      // right column, down
            right--;
            if (top <= bottom) {                                                      // a row is still left
                for (int j = right; j >= left; j--) res.push_back(matrix[bottom][j]); // bottom row, right -> left
                bottom--;
            }
            if (left <= right) {                                                      // a column is still left
                for (int i = bottom; i >= top; i--) res.push_back(matrix[i][left]);   // left column, up
                left++;
            }
        }
        return res;
    }
};
// ---- tests ----
vector<int> brute(vector<vector<int>> &a) {   // direction-turning walk with a visited grid
    int m = a.size(), n = a[0].size(), dr[] = {0,1,0,-1}, dc[] = {1,0,-1,0}, r = 0, c = 0, d = 0;
    vector<vector<bool>> seen(m, vector<bool>(n)); vector<int> res;
    for (int k = 0; k < m * n; k++) {
        res.push_back(a[r][c]); seen[r][c] = true;
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nc < 0 || nr >= m || nc >= n || seen[nr][nc]) { d = (d + 1) % 4; nr = r + dr[d]; nc = c + dc[d]; }
        r = nr; c = nc;
    }
    return res;
}
int main() {
    bool ok = true;
    { vector<vector<int>> a{{1,2,3},{4,5,6},{7,8,9}}; ok &= Solution().spiralOrder(a) == vector<int>{1,2,3,6,9,8,7,4,5}; }
    { vector<vector<int>> a{{1,2,3,4},{5,6,7,8},{9,10,11,12}}; ok &= Solution().spiralOrder(a) == vector<int>{1,2,3,4,8,12,11,10,9,5,6,7}; }
    for (int m = 1; m <= 10 && ok; m++) for (int n = 1; n <= 10; n++) {
        vector<vector<int>> a(m, vector<int>(n)); int v = 0; for (auto &r : a) for (auto &x : r) x = v++;
        if (Solution().spiralOrder(a) != brute(a)) { ok = false; cout << "FAIL 54 brute\n"; }
    }
    cout << (ok ? "OK 54" : "FAIL 54") << "\n";
}
