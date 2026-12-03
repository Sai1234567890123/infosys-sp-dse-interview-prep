// LC 808 Soup Servings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    double soupServings(int n) {
        if (n >= 4800) return 1.0;          // A is served faster on average; the answer is within 1e-5 of 1 here
        int m = (n + 24) / 25;              // work in units of 25 mL (round up)
        // dp[a][b] = answer when a units of A and b units of B remain
        vector<vector<double>> dp(m + 1, vector<double>(m + 1, 0.0));
        int da[4] = {4, 3, 2, 1}, db[4] = {0, 1, 2, 3};
        for (int a = 0; a <= m; a++)
            for (int b = 0; b <= m; b++) {
                if (a == 0 && b == 0) { dp[a][b] = 0.5; continue; }   // both empty together
                if (a == 0) { dp[a][b] = 1.0; continue; }            // A empty first
                if (b == 0) { dp[a][b] = 0.0; continue; }            // B empty first
                double s = 0;
                for (int o = 0; o < 4; o++) s += dp[max(0, a - da[o])][max(0, b - db[o])];
                dp[a][b] = s / 4;
            }
        return dp[m][m];
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= fabs(Solution().soupServings(50) - 0.625) < 1e-5;
    ok &= fabs(Solution().soupServings(100) - 0.71875) < 1e-5;
    ok &= fabs(Solution().soupServings(0) - 0.5) < 1e-5;
    ok &= fabs(Solution().soupServings(4799) - 1.0) < 1e-5;      // cutoff is safe
    ok &= fabs(Solution().soupServings(1000000000) - 1.0) < 1e-5;
    cout << (ok ? "OK 808" : "FAIL 808") << "\n";
}
