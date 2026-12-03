// LC 279 Perfect Squares
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numSquares(int n) {
        vector<int> dp(n + 1, INT_MAX);   // dp[v] = fewest squares summing to v
        dp[0] = 0;
        for (int v = 1; v <= n; v++)
            for (int s = 1; s * s <= v; s++)          // last square used is s*s
                dp[v] = min(dp[v], dp[v - s * s] + 1);
        return dp[n];
    }
};
// ---- tests ----
// independent check: Lagrange (<= 4) and Legendre (4 iff n = 4^a (8b + 7))
int mathAns(int n) {
    auto isSq = [](int x) { int r = sqrt(x); while (r * r > x) r--; while ((r + 1) * (r + 1) <= x) r++; return r * r == x; };
    if (isSq(n)) return 1;
    int m = n; while (m % 4 == 0) m /= 4;
    if (m % 8 == 7) return 4;
    for (int a = 1; a * a <= n; a++) if (isSq(n - a * a)) return 2;
    return 3;
}
int main() {
    bool ok = true;
    ok &= Solution().numSquares(12) == 3;
    ok &= Solution().numSquares(13) == 2;
    for (int n = 1; n <= 600 && ok; n++) if (Solution().numSquares(n) != mathAns(n)) ok = false;
    ok &= Solution().numSquares(10000) == mathAns(10000) && Solution().numSquares(9999) == mathAns(9999);
    cout << (ok ? "OK 279" : "FAIL 279") << "\n";
}
