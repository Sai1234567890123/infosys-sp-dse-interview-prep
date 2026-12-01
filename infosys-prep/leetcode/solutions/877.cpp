// LC 877 Stone Game
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool stoneGame(vector<int>& piles) {
        int n = piles.size();
        // dp[i][j] = (current player's stones) - (opponent's stones) on piles[i..j] with best play
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int i = 0; i < n; i++) dp[i][i] = piles[i];
        for (int len = 2; len <= n; len++)
            for (int i = 0; i + len - 1 < n; i++) {
                int j = i + len - 1;
                dp[i][j] = max(piles[i] - dp[i + 1][j], piles[j] - dp[i][j - 1]);
            }
        return dp[0][n - 1] > 0;   // (math fact: with even n and odd sum this is always true)
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{5,3,4,5}; if (Solution().stoneGame(a) != true) { ok = false; cout << "FAIL 877 ex1\n"; } }
    { vector<int> a{3,7,2,3}; if (Solution().stoneGame(a) != true) { ok = false; cout << "FAIL 877 ex2\n"; } }
    if (ok) cout << "OK 877\n";
}
