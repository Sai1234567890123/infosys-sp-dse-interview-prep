// LC 2201 Count Artifacts That Can Be Extracted
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int digArtifacts(int n, vector<vector<int>>& artifacts, vector<vector<int>>& dig) {
        vector<vector<bool>> dug(n, vector<bool>(n, false));
        for (auto& d : dig) dug[d[0]][d[1]] = true;  // mark excavated cells
        int cnt = 0;
        for (auto& a : artifacts) {
            bool all = true;                          // each artifact covers at most 4 cells
            for (int r = a[0]; r <= a[2] && all; r++)
                for (int c = a[1]; c <= a[3]; c++)
                    if (!dug[r][c]) { all = false; break; }
            cnt += all;
        }
        return cnt;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> a{{0,0,0,0},{0,1,1,1}}, d{{0,0},{0,1}}; ok &= Solution().digArtifacts(2,a,d) == 1; }
    { vector<vector<int>> a{{0,0,0,0},{0,1,1,1}}, d{{0,0},{0,1},{1,1}}; ok &= Solution().digArtifacts(2,a,d) == 2; }
    puts(ok ? "OK 2201" : "FAIL 2201");
}
