// LC 3343 Count Number of Balanced Permutations
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const long long MOD = 1e9 + 7;
    long long pw(long long b, long long e) { long long r = 1; b %= MOD; for (; e; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD; return r; }
public:
    int countBalancedPermutations(string num) {
        int n = num.size(), total = 0;
        vector<int> cnt(10, 0);
        for (char ch : num) { cnt[ch - '0']++; total += ch - '0'; }
        if (total % 2) return 0;                       // halves can't match
        int half = total / 2, E = (n + 1) / 2, O = n / 2;   // slots at even / odd indices
        vector<long long> f(n + 1, 1), inv(n + 1, 1);
        for (int i = 1; i <= n; i++) f[i] = f[i - 1] * i % MOD;
        for (int i = 0; i <= n; i++) inv[i] = pw(f[i], MOD - 2);
        // dp[j][s] = sum over choices so far of prod 1/(a_d! (cnt_d-a_d)!), j digits put on even slots with sum s
        vector<vector<long long>> dp(E + 1, vector<long long>(half + 1, 0));
        dp[0][0] = 1;
        for (int d = 0; d <= 9; d++) {
            if (!cnt[d]) continue;
            vector<vector<long long>> nd(E + 1, vector<long long>(half + 1, 0));
            for (int j = 0; j <= E; j++) for (int s = 0; s <= half; s++) {
                if (!dp[j][s]) continue;
                for (int a = 0; a <= cnt[d] && j + a <= E && s + a * d <= half; a++) {   // a copies of d go to even slots
                    long long w = inv[a] * inv[cnt[d] - a] % MOD;
                    nd[j + a][s + a * d] = (nd[j + a][s + a * d] + dp[j][s] * w) % MOD;
                }
            }
            dp = nd;
        }
        // arrange even slots (E!) and odd slots (O!), dividing out equal digits
        return (int)(dp[E][half] * f[E] % MOD * f[O] % MOD);
    }
};
// ---- tests ----
int brute(string s) {
    sort(s.begin(), s.end()); int c = 0;
    do { int a = 0; for (int i = 0; i < (int)s.size(); i++) a += (i % 2 ? -1 : 1) * (s[i] - '0'); c += a == 0; } while (next_permutation(s.begin(), s.end()));
    return c;
}
int main() {
    bool ok = true;
    ok &= Solution().countBalancedPermutations("123") == 2;
    ok &= Solution().countBalancedPermutations("112") == 1;
    ok &= Solution().countBalancedPermutations("12345") == 0;
    if (!ok) cout << "FAIL 3343 examples\n";
    mt19937 rng(3343);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 7; string s; int dmax = 1 + rng() % 9;
        for (int i = 0; i < n; i++) s += char('0' + rng() % (dmax + 1));
        if (Solution().countBalancedPermutations(s) != brute(s)) { ok = false; cout << "FAIL 3343 brute " << s << "\n"; }
    }
    cout << (ok ? "OK 3343" : "FAIL 3343") << "\n";
}
