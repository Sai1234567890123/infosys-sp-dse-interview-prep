// LC 2596 Check Knight Tour Configuration
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool checkValidGrid(vector<vector<int>>& grid) {
        int n = grid.size();
        if (grid[0][0] != 0) return false;            // tour must start top-left
        vector<pair<int,int>> pos(n * n);              // pos[t] = cell visited at step t
        for (int r = 0; r < n; r++)
            for (int c = 0; c < n; c++) pos[grid[r][c]] = {r, c};
        for (int t = 1; t < n * n; t++) {
            int dr = abs(pos[t].first - pos[t - 1].first), dc = abs(pos[t].second - pos[t - 1].second);
            if (dr * dc != 2) return false;            // knight move <=> {1,2} differences
        }
        return true;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> g, bool e) { if (Solution().checkValidGrid(g) != e) ok = false, cout << "FAIL 2596 ex\n"; };
    chk({{0,11,16,5,20},{17,4,19,10,15},{12,1,8,21,6},{3,18,23,14,9},{24,13,2,7,22}}, true);
    chk({{0,3,6},{5,8,1},{2,7,4}}, false);
    chk({{24,11,22,17,4},{21,16,5,12,9},{6,23,10,3,18},{15,20,1,8,13},{0,7,14,19,2}}, false); // own test: does not start at (0,0)
    if (ok) cout << "OK 2596\n";
}
