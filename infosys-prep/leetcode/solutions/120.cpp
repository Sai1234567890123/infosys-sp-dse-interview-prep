// LC 120 Triangle
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumTotal(vector<vector<int>>& triangle) {
        // bottom-up: dp[j] = min path sum from (row, j) down to the bottom
        vector<int> dp = triangle.back();
        for (int r = (int)triangle.size() - 2; r >= 0; r--)
            for (int j = 0; j <= r; j++)
                dp[j] = triangle[r][j] + min(dp[j], dp[j + 1]);   // go to j or j+1 below
        return dp[0];
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& t, int r, int j) { if (r == (int)t.size()) return 0; return t[r][j] + min(brute(t, r + 1, j), brute(t, r + 1, j + 1)); }
int main() {
    bool ok = true;
    { vector<vector<int>> t{{2},{3,4},{6,5,7},{4,1,8,3}}; ok &= Solution().minimumTotal(t) == 11; }
    { vector<vector<int>> t{{-10}}; ok &= Solution().minimumTotal(t) == -10; }
    mt19937 rng(120);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 8; vector<vector<int>> t(n); for (int r = 0; r < n; r++) { t[r].resize(r + 1); for (auto &x : t[r]) x = (int)(rng() % 21) - 10; }
        int exp = brute(t, 0, 0); if (Solution().minimumTotal(t) != exp) ok = false;
    }
    cout << (ok ? "OK 120" : "FAIL 120") << "\n";
}
