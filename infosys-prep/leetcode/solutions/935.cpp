// LC 935 Knight Dialer
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int knightDialer(int n) {
        const long long MOD = 1e9 + 7;
        // digits a knight can jump to from each key
        vector<vector<int>> nxt = {{4,6},{6,8},{7,9},{4,8},{0,3,9},{},{0,1,7},{2,6},{1,3},{2,4}};
        vector<long long> dp(10, 1);          // numbers of length 1 ending at each digit
        for (int len = 2; len <= n; len++) {
            vector<long long> nd(10, 0);
            for (int d = 0; d < 10; d++)
                for (int t : nxt[d]) nd[t] = (nd[t] + dp[d]) % MOD;
            dp = nd;
        }
        long long res = 0;
        for (long long x : dp) res = (res + x) % MOD;
        return (int)res;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    ok &= sol.knightDialer(1) == 10;
    ok &= sol.knightDialer(2) == 20;
    ok &= sol.knightDialer(3131) == 136006598;
    puts(ok ? "OK 935" : "FAIL 935");
}
