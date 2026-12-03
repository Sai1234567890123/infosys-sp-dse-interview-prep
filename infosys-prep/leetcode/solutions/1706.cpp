// LC 1706 Where Will the Ball Fall
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findBall(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<int> ans(n);
        for (int start = 0; start < n; start++) {
            int c = start;
            for (int r = 0; r < m && c != -1; r++) {
                int nc = c + grid[r][c];   // 1 sends the ball right, -1 sends it left
                // stuck if it hits a wall or the neighbor board slopes the other way (a "V")
                if (nc < 0 || nc >= n || grid[r][nc] != grid[r][c]) c = -1;
                else c = nc;
            }
            ans[start] = c;
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<vector<int>> a = {{1,1,1,-1,-1},{1,1,1,-1,-1},{-1,-1,-1,1,1},{1,1,1,1,-1},{-1,-1,-1,-1,-1}};
    vector<vector<int>> b = {{-1}};
    vector<vector<int>> c = {{1,1,1,1,1,1},{-1,-1,-1,-1,-1,-1},{1,1,1,1,1,1},{-1,-1,-1,-1,-1,-1}};
    if (Solution().findBall(a) != vector<int>{1,-1,-1,-1,-1}) { ok = false; cout << "FAIL 1706 ex1\n"; }
    if (Solution().findBall(b) != vector<int>{-1}) { ok = false; cout << "FAIL 1706 ex2\n"; }
    if (Solution().findBall(c) != vector<int>{0,1,2,3,4,-1}) { ok = false; cout << "FAIL 1706 ex3\n"; }
    if (ok) cout << "OK 1706\n";
}
