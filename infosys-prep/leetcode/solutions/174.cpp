// LC 174 Dungeon Game
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int calculateMinimumHP(vector<vector<int>>& dungeon) {
        int m = dungeon.size(), n = dungeon[0].size();
        // need[i][j] = minimum health when ENTERING room (i,j) to still reach the princess alive.
        // Fill backwards from the princess, because the future decides what you need now.
        vector<vector<int>> need(m + 1, vector<int>(n + 1, INT_MAX));
        need[m][n-1] = need[m-1][n] = 1;                          // after the last room you need just 1
        for (int i = m - 1; i >= 0; i--)
            for (int j = n - 1; j >= 0; j--) {
                int next = min(need[i+1][j], need[i][j+1]);       // go to the cheaper neighbour
                need[i][j] = max(1, next - dungeon[i][j]);        // health can never be below 1
            }
        return need[0][0];
    }
};
// ---- tests ----
int best;
void dfs(vector<vector<int>>& d, int i, int j, int sum, int mn) {
    sum += d[i][j]; mn = min(mn, sum);
    int m = d.size(), n = d[0].size();
    if (i == m - 1 && j == n - 1) { best = min(best, max(1, 1 - mn)); return; }
    if (i + 1 < m) dfs(d, i + 1, j, sum, mn);
    if (j + 1 < n) dfs(d, i, j + 1, sum, mn);
}
int main() {
    bool ok = true;
    vector<vector<int>> d1{{-2,-3,3},{-5,-10,1},{10,30,-5}}, d2{{0}};
    ok &= Solution().calculateMinimumHP(d1) == 7;
    ok &= Solution().calculateMinimumHP(d2) == 1;
    mt19937 rng(8);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5; vector<vector<int>> d(m, vector<int>(n));
        for (auto &r : d) for (auto &x : r) x = (int)(rng() % 41) - 25;
        best = INT_MAX; dfs(d, 0, 0, 0, INT_MAX);
        if (Solution().calculateMinimumHP(d) != best) ok = false;
    }
    cout << (ok ? "OK 174" : "FAIL 174") << "\n";
}
