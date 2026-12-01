// LC 59 Spiral Matrix II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> generateMatrix(int n) {
        vector<vector<int>> a(n, vector<int>(n, 0));
        int dr[] = {0, 1, 0, -1}, dc[] = {1, 0, -1, 0};   // right, down, left, up
        int r = 0, c = 0, d = 0;
        for (int v = 1; v <= n * n; v++) {
            a[r][c] = v;
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= n || nc < 0 || nc >= n || a[nr][nc] != 0) {   // wall or filled: turn right
                d = (d + 1) % 4; nr = r + dr[d]; nc = c + dc[d];
            }
            r = nr; c = nc;
        }
        return a;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().generateMatrix(3) == vector<vector<int>>{{1,2,3},{8,9,4},{7,6,5}};
    ok &= Solution().generateMatrix(1) == vector<vector<int>>{{1}};
    ok &= Solution().generateMatrix(4) == vector<vector<int>>{{1,2,3,4},{12,13,14,5},{11,16,15,6},{10,9,8,7}};
    cout << (ok ? "OK 59" : "FAIL 59") << "\n";
}
