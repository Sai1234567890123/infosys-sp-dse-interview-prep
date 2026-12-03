// LC 2585 Number of Ways to Earn Points
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int waysToReachTarget(int target, vector<vector<int>>& types) {
        const int MOD = 1e9 + 7;
        vector<long long> dp(target + 1, 0);
        dp[0] = 1;                                    // one way to score 0 with no types
        for (auto& t : types) {
            int cnt = t[0], mk = t[1];
            for (int s = target; s >= 0; s--) {       // go down so dp[s - j*mk] is still the old row
                long long ways = 0;
                for (int j = 1; j <= cnt && j * mk <= s; j++) ways += dp[s - j * mk];
                dp[s] = (dp[s] + ways) % MOD;         // j = 0 is the old dp[s]
            }
        }
        return dp[target];
    }
};
// ---- tests ----
long long brute(int i, int rem, vector<vector<int>>& ty) {
    if (i == (int)ty.size()) return rem == 0;
    long long r = 0;
    for (int j = 0; j <= ty[i][0] && j * ty[i][1] <= rem; j++) r += brute(i + 1, rem - j * ty[i][1], ty);
    return r;
}
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> a = {{6,1},{3,2},{2,3}}, b = {{50,1},{50,2},{50,5}};
    ok &= sol.waysToReachTarget(6, a) == 7;
    ok &= sol.waysToReachTarget(5, b) == 4;
    ok &= sol.waysToReachTarget(18, a) == 1;
    mt19937 rng(15);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 4 + 1, tg = rng() % 20 + 1; vector<vector<int>> ty(n);
        for (auto& x : ty) x = {(int)(rng() % 5 + 1), (int)(rng() % 5 + 1)};
        if (sol.waysToReachTarget(tg, ty) != brute(0, tg, ty)) ok = false;
    }
    puts(ok ? "OK 2585" : "FAIL 2585");
}
