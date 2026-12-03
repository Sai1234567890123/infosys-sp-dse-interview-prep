// LC 837 New 21 Game
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    double new21Game(int n, int k, int maxPts) {
        if (k == 0 || n >= k - 1 + maxPts) return 1.0;   // every final score is <= n
        vector<double> dp(n + 1, 0.0);                    // dp[i] = probability of ever having exactly i points
        dp[0] = 1.0;
        double window = 1.0, ans = 0.0;                   // window = sum of dp[j] for drawable j < k in [i-maxPts, i-1]
        for (int i = 1; i <= n; i++) {
            dp[i] = window / maxPts;
            if (i < k) window += dp[i];                   // still drawing from i
            else ans += dp[i];                            // stopped at i (k <= i <= n)
            if (i - maxPts >= 0 && i - maxPts < k) window -= dp[i - maxPts];   // slide out
        }
        return ans;
    }
};
// ---- tests ----
double brute(int n, int k, int m) {        // direct O(n*m) DP over all reachable scores
    int top = k + m; vector<double> p(top + 1, 0); p[0] = 1;
    for (int i = 0; i < k; i++) for (int d = 1; d <= m; d++) p[i + d] += p[i] / m;
    double r = 0; for (int i = k; i <= min(n, top); i++) r += p[i];
    if (k == 0) r = 1;
    return r;
}
int main() {
    bool ok = true;
    ok &= fabs(Solution().new21Game(10, 1, 10) - 1.0) < 1e-5;
    ok &= fabs(Solution().new21Game(6, 1, 10) - 0.6) < 1e-5;
    ok &= fabs(Solution().new21Game(21, 17, 10) - 0.73278) < 1e-5;
    if (!ok) cout << "FAIL 837 examples\n";
    mt19937 rng(837);
    for (int it = 0; it < 500 && ok; it++) {
        int k = rng() % 30, n = k + rng() % 30, m = 1 + rng() % 15;
        if (fabs(Solution().new21Game(n, k, m) - brute(n, k, m)) > 1e-9) { ok = false; cout << "FAIL 837 brute " << n << " " << k << " " << m << "\n"; }
    }
    cout << (ok ? "OK 837" : "FAIL 837") << "\n";
}
