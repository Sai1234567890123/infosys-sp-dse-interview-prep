// LC 486 Predict the Winner
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool predictTheWinner(vector<int>& nums) {
        int n = nums.size();
        // dp[i][j] = (current player's score) - (opponent's score) on nums[i..j] with optimal play
        vector<vector<long long>> dp(n, vector<long long>(n, 0));
        for (int i = n - 1; i >= 0; i--) {
            dp[i][i] = nums[i];
            for (int j = i + 1; j < n; j++)
                // take an end, then the opponent becomes "current" on the rest
                dp[i][j] = max(nums[i] - dp[i + 1][j], nums[j] - dp[i][j - 1]);
        }
        return dp[0][n - 1] >= 0;              // ties go to player 1
    }
};
// ---- tests ----
long long go(vector<int> &a, int i, int j) { if (i > j) return 0; return max(a[i] - go(a, i + 1, j), a[j] - go(a, i, j - 1)); }
int main() {
    bool ok = true;
    { vector<int> a{1,5,2}; ok &= Solution().predictTheWinner(a) == false; }
    { vector<int> a{1,5,233,7}; ok &= Solution().predictTheWinner(a) == true; }
    mt19937 rng(486);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto &x : a) x = rng() % 10;
        if (Solution().predictTheWinner(a) != (go(a, 0, n - 1) >= 0)) { ok = false; cout << "FAIL 486 brute\n"; }
    }
    cout << (ok ? "OK 486" : "FAIL 486") << "\n";
}
