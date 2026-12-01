// LC 375 Guess Number Higher or Lower II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int getMoneyAmount(int n) {
        // dp[l][r] = money needed to guarantee a win when the number is in [l, r]
        vector<vector<int>> dp(n + 2, vector<int>(n + 2, 0));
        for (int len = 2; len <= n; len++)
            for (int l = 1; l + len - 1 <= n; l++) {
                int r = l + len - 1, best = INT_MAX;
                for (int g = l; g <= r; g++) {
                    // pay g, then the opponent sends us to the worse side
                    int cost = g + max(g > l ? dp[l][g - 1] : 0, g < r ? dp[g + 1][r] : 0);
                    best = min(best, cost);
                }
                dp[l][r] = best;
            }
        return dp[1][n];
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<pair<int,int>> tc = {{10,16},{1,0},{2,1}};
    for (auto [n, e] : tc) if (Solution().getMoneyAmount(n) != e) { ok = false; cout << "FAIL 375 n=" << n << "\n"; }
    if (ok) cout << "OK 375\n";
}
