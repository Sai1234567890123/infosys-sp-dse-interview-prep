// LC 2930 Number of Strings Which Can Be Rearranged to Contain Substring
#include <bits/stdc++.h>
using namespace std;
class Solution {
    const long long MOD = 1e9 + 7;
    long long pw(long long b, long long e) { long long r = 1; b %= MOD; for (; e > 0; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD; return r; }
public:
    int stringCount(int n) {
        // good = has >= 1 'l', >= 2 'e', >= 1 't'. Count bad strings by inclusion-exclusion over
        // A: no 'l', B: no 't', C: at most one 'e'.
        long long N = n;
        auto atMostOneE = [&](long long base) {      // strings over `base` letters (incl. 'e') with <= 1 'e'
            return (pw(base - 1, N) + N % MOD * pw(base - 1, N - 1)) % MOD;
        };
        long long A = pw(25, N), B = pw(25, N), C = atMostOneE(26);
        long long AB = pw(24, N), AC = atMostOneE(25), BC = atMostOneE(25);
        long long ABC = atMostOneE(24);
        long long bad = ((A + B + C - AB - AC - BC + ABC) % MOD + 2 * MOD) % MOD;
        return ((pw(26, N) - bad) % MOD + MOD) % MOD;
    }
};
// ---- tests ----
int dpCount(int n) {   // DP over states (#l capped at 1, #e capped at 2, #t capped at 1)
    const long long MOD = 1e9 + 7;
    vector<long long> dp(12, 0); dp[0] = 1;
    auto id = [](int l, int e, int t) { return (l * 3 + e) * 2 + t; };
    for (int i = 0; i < n; i++) {
        vector<long long> nd(12, 0);
        for (int l = 0; l < 2; l++) for (int e = 0; e < 3; e++) for (int t = 0; t < 2; t++) {
            long long v = dp[id(l, e, t)]; if (!v) continue;
            nd[id(1, e, t)] = (nd[id(1, e, t)] + v) % MOD;
            nd[id(l, min(e + 1, 2), t)] = (nd[id(l, min(e + 1, 2), t)] + v) % MOD;
            nd[id(l, e, 1)] = (nd[id(l, e, 1)] + v) % MOD;
            nd[id(l, e, t)] = (nd[id(l, e, t)] + 23 * v) % MOD;
        }
        dp = nd;
    }
    return dp[id(1, 2, 1)];
}
int main() {
    bool ok = true;
    ok &= Solution().stringCount(4) == 12;
    ok &= Solution().stringCount(10) == 83943898;
    for (int n = 1; n <= 300 && ok; n++) if (Solution().stringCount(n) != dpCount(n)) { ok = false; cout << "FAIL 2930 brute " << n << "\n"; }
    cout << (ok ? "OK 2930" : "FAIL 2930") << "\n";
}
