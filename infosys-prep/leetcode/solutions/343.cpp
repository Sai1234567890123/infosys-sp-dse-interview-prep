// LC 343 Integer Break
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int integerBreak(int n) {
        if (n <= 3) return n - 1;                       // must split into at least two parts
        int prod = 1;
        while (n > 4) { prod *= 3; n -= 3; }            // 3s give the largest product per unit
        return prod * n;                                // remaining 2, 3 or 4 (4 = 2*2)
    }
};
// ---- tests ----
long long dp(int n) {   // classic DP: best[i] = max over j of max(j, best[j]) * (i-j)
    vector<long long> b(n + 1, 0); b[1] = 1;
    for (int i = 2; i <= n; i++) for (int j = 1; j < i; j++) b[i] = max(b[i], max((long long)j, b[j]) * (i - j));
    return b[n];
}
int main() {
    bool ok = true;
    ok &= Solution().integerBreak(2) == 1;
    ok &= Solution().integerBreak(10) == 36;
    for (int n = 2; n <= 58 && ok; n++) ok &= Solution().integerBreak(n) == dp(n);
    cout << (ok ? "OK 343" : "FAIL 343") << endl;
}
