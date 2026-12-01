// LC 1866 Number of Ways to Rearrange Sticks With K Sticks Visible
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int rearrangeSticks(int n, int k) {
        const long long MOD = 1e9 + 7;
        // dp[j] after processing i sticks = ways with j visible. Place the SHORTEST stick last:
        // at the front it is visible (dp[i-1][j-1]); behind any of the i-1 others it is hidden ((i-1)*dp[i-1][j])
        vector<long long> dp(k + 1, 0);
        dp[0] = 1;
        for (int i = 1; i <= n; i++)
            for (int j = min(i, k); j >= 0; j--)
                dp[j] = ((j ? dp[j - 1] : 0) + (long long)(i - 1) * dp[j]) % MOD;
        return dp[k];
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    ok &= s.rearrangeSticks(3, 2) == 3; ok &= s.rearrangeSticks(5, 5) == 1; ok &= s.rearrangeSticks(20, 11) == 647427950;
    for (int n = 1; n <= 7; n++) {
        vector<int> p(n); iota(p.begin(), p.end(), 1); vector<int> cnt(n + 1, 0);
        do { int mx = 0, v = 0; for (int x : p) if (x > mx) { mx = x; v++; } cnt[v]++; } while (next_permutation(p.begin(), p.end()));
        for (int k = 1; k <= n; k++) ok &= s.rearrangeSticks(n, k) == cnt[k];
    }
    cout << (ok ? "OK 1866" : "FAIL 1866") << endl;
}
