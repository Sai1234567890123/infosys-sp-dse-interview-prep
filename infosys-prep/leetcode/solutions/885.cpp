// LC 885 Spiral Matrix III
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> spiralMatrixIII(int rows, int cols, int rStart, int cStart) {
        int dr[4] = {0, 1, 0, -1}, dc[4] = {1, 0, -1, 0};   // east, south, west, north
        vector<vector<int>> res = {{rStart, cStart}};
        int r = rStart, c = cStart, dir = 0;
        for (int len = 1; (int)res.size() < rows * cols; len++) {
            for (int twice = 0; twice < 2; twice++) {        // leg lengths 1,1,2,2,3,3,...
                for (int s = 0; s < len; s++) {
                    r += dr[dir]; c += dc[dir];
                    if (r >= 0 && r < rows && c >= 0 && c < cols) res.push_back({r, c});  // record only inside
                }
                dir = (dir + 1) % 4;                         // turn clockwise
            }
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    ok &= s.spiralMatrixIII(1, 4, 0, 0) == vector<vector<int>>({{0,0},{0,1},{0,2},{0,3}});
    ok &= s.spiralMatrixIII(5, 6, 1, 4) == vector<vector<int>>({{1,4},{1,5},{2,5},{2,4},{2,3},{1,3},{0,3},{0,4},{0,5},{3,5},{3,4},{3,3},{3,2},{2,2},{1,2},{0,2},{4,5},{4,4},{4,3},{4,2},{4,1},{3,1},{2,1},{1,1},{0,1},{4,0},{3,0},{2,0},{1,0},{0,0}});
    cout << (ok ? "OK 885" : "FAIL 885") << endl;
}
