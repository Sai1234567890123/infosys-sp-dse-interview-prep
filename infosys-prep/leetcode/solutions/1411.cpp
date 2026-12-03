// LC 1411 Number of Ways to Paint N x 3 Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numOfWays(int n) {
        const long long MOD = 1e9 + 7;
        long long aba = 6, abc = 6;   // row 1: 6 two-colour rows (ABA), 6 three-colour rows (ABC)
        for (int i = 2; i <= n; i++) {
            long long na = (3 * aba + 2 * abc) % MOD;   // rows of type ABA that fit under each type
            long long nc = (2 * aba + 2 * abc) % MOD;   // rows of type ABC that fit under each type
            aba = na; abc = nc;
        }
        return (aba + abc) % MOD;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int n, long long exp) { int r = Solution().numOfWays(n); if (r != exp) { ok = false; printf("FAIL 1411 n=%d got %d exp %lld\n", n, r, exp); } };
    chk(1, 12); chk(5000, 30228214);
    // brute: DP over all 12 explicit valid rows
    vector<array<int,3>> rows;
    for (int a = 0; a < 3; a++) for (int b = 0; b < 3; b++) for (int c = 0; c < 3; c++) if (a != b && b != c) rows.push_back({a, b, c});
    vector<long long> dp(rows.size(), 1);
    for (int n = 1; n <= 60; n++) {
        long long tot = 0; for (auto x : dp) tot = (tot + x) % 1000000007; chk(n, tot);
        vector<long long> nd(rows.size(), 0);
        for (size_t i = 0; i < rows.size(); i++) for (size_t j = 0; j < rows.size(); j++)
            if (rows[i][0] != rows[j][0] && rows[i][1] != rows[j][1] && rows[i][2] != rows[j][2]) nd[j] = (nd[j] + dp[i]) % 1000000007;
        dp = nd;
    }
    if (ok) puts("OK 1411");
}
