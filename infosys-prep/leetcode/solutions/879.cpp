// LC 879 Profitable Schemes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int profitableSchemes(int n, int minProfit, vector<int>& group, vector<int>& profit) {
        const int MOD = 1e9 + 7;
        // dp[g][p] = number of schemes using exactly g members with profit min(total, minProfit) == p
        vector<vector<long long>> dp(n + 1, vector<long long>(minProfit + 1, 0));
        dp[0][0] = 1;
        for (size_t c = 0; c < group.size(); c++) {
            int gc = group[c], pc = profit[c];
            for (int g = n; g >= gc; g--)              // backwards: each crime used at most once
                for (int p = minProfit; p >= 0; p--) {
                    int np = min(minProfit, p + pc);   // cap profit, "at least minProfit" all merge
                    dp[g][np] = (dp[g][np] + dp[g - gc][p]) % MOD;
                }
        }
        long long ans = 0;
        for (int g = 0; g <= n; g++) ans = (ans + dp[g][minProfit]) % MOD;
        return ans;
    }
};
// ---- tests ----
int brute(int n, int mp, vector<int> g, vector<int> p) {
    int m = g.size(), cnt = 0;
    for (int s = 0; s < (1 << m); s++) {
        int gg = 0, pp = 0;
        for (int i = 0; i < m; i++) if (s >> i & 1) gg += g[i], pp += p[i];
        if (gg <= n && pp >= mp) cnt++;
    }
    return cnt;
}
int main() {
    bool ok = true;
    { vector<int> g{2,2}, p{2,3}; if (Solution().profitableSchemes(5,3,g,p) != 2) ok = false, cout << "FAIL 879 ex1\n"; }
    { vector<int> g{2,3,5}, p{6,7,8}; if (Solution().profitableSchemes(10,5,g,p) != 7) ok = false, cout << "FAIL 879 ex2\n"; }
    mt19937 rng(1);
    for (int t = 0; t < 400; t++) {
        int m = rng() % 10 + 1, n = rng() % 20 + 1, mp = rng() % 15;
        vector<int> g(m), p(m);
        for (int i = 0; i < m; i++) g[i] = rng() % 6 + 1, p[i] = rng() % 6;
        if (Solution().profitableSchemes(n, mp, g, p) != brute(n, mp, g, p)) { ok = false; cout << "FAIL 879 brute\n"; break; }
    }
    if (ok) cout << "OK 879\n";
}
