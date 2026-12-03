// LC 3336 Find the Number of Subsequences With Equal GCD
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int subsequencePairCount(vector<int>& nums) {
        const int MOD = 1e9 + 7, M = 201;
        // g[a][b] = gcd(a, b) table; gcd(0, x) = x means "empty so far"
        vector<vector<int>> g(M, vector<int>(M));
        for (int a = 0; a < M; a++) for (int b = 0; b < M; b++) g[a][b] = __gcd(a, b);
        // dp[a][b] = ways so far where seq1 has gcd a and seq2 has gcd b (0 = empty)
        vector<vector<int>> dp(M, vector<int>(M, 0)), nd;
        dp[0][0] = 1;
        for (int x : nums) {
            nd = dp;                                          // option 1: skip x
            for (int a = 0; a < M; a++) for (int b = 0; b < M; b++) {
                int v = dp[a][b];
                if (!v) continue;
                int na = g[a][x], nb = g[b][x];
                nd[na][b] = (nd[na][b] + v) % MOD;            // option 2: put x in seq1
                nd[a][nb] = (nd[a][nb] + v) % MOD;            // option 3: put x in seq2
            }
            dp.swap(nd);
        }
        long long ans = 0;
        for (int a = 1; a < M; a++) ans += dp[a][a];          // both non-empty with equal gcd
        return (int)(ans % MOD);
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int n = a.size(), p = 1; for (int i = 0; i < n; i++) p *= 3;
    long long c = 0;
    for (int m = 0; m < p; m++) {
        int t = m, g1 = 0, g2 = 0;
        for (int i = 0; i < n; i++) { int d = t % 3; t /= 3; if (d == 1) g1 = __gcd(g1, a[i]); else if (d == 2) g2 = __gcd(g2, a[i]); }
        if (g1 && g2 && g1 == g2) c++;
    }
    return (int)c;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int exp) { int r = Solution().subsequencePairCount(a); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk({1,2,3,4}, 10);
    chk({10,20,30}, 2);
    chk({1,1,1,1}, 50);
    mt19937 rng(31);
    for (int it = 0; it < 200 && ok; it++) {
        int n = 1 + rng() % 7; vector<int> a(n);
        for (auto &x : a) x = 1 + rng() % 12;
        chk(a, brute(a));
    }
    { vector<int> big(200); for (int i = 0; i < 200; i++) big[i] = 1 + i; auto t0 = clock(); Solution().subsequencePairCount(big); if ((clock() - t0) / (double)CLOCKS_PER_SEC > 2) { ok = false; cout << "slow\n"; } }
    cout << (ok ? "OK 3336" : "FAIL 3336") << "\n";
}
