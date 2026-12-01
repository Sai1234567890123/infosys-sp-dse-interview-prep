// LC 62 Unique Paths
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int uniquePaths(int m, int n) {
        // Any path is (m-1) downs and (n-1) rights in some order: C(m+n-2, m-1).
        long long res = 1;
        int k = min(m, n) - 1, total = m + n - 2;
        for (int i = 1; i <= k; i++)
            res = res * (total - k + i) / i;  // stays an integer: it is C(total-k+i, i) at every step
        return (int)res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    if (Solution().uniquePaths(3, 7) != 28) { ok = false; cout << "FAIL 62 ex1\n"; }
    if (Solution().uniquePaths(3, 2) != 3) { ok = false; cout << "FAIL 62 ex2\n"; }
    vector<vector<long long>> dp(101, vector<long long>(101, 1)); // brute grid DP
    for (int i = 1; i < 101; i++) for (int j = 1; j < 101; j++) dp[i][j] = min(dp[i-1][j] + dp[i][j-1], (long long)4e18 / 4);
    for (int m = 1; m <= 100 && ok; m++) for (int n = 1; n <= 100; n++)
        if (dp[m-1][n-1] <= 2000000000LL && Solution().uniquePaths(m, n) != dp[m-1][n-1]) { ok = false; cout << "FAIL 62 brute\n"; break; }
    if (ok) cout << "OK 62\n";
}
