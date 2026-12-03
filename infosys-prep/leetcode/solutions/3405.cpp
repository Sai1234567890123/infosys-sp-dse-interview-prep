// LC 3405 Count the Number of Arrays with K Matching Adjacent Elements
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const long long MOD = 1e9 + 7;
    long long pw(long long b, long long e) { long long r = 1; b %= MOD; for (; e > 0; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD; return r; }
public:
    int countGoodArrays(int n, int m, int k) {
        vector<long long> f(n + 1, 1);
        for (int i = 1; i <= n; i++) f[i] = f[i - 1] * i % MOD;
        // choose which k of the n-1 adjacent pairs are equal: C(n-1, k)
        long long c = f[n - 1] * pw(f[k], MOD - 2) % MOD * pw(f[n - 1 - k], MOD - 2) % MOD;
        // first element: m choices; each of the n-1-k "change" pairs: m-1 choices
        return (int)(c * m % MOD * pw(m - 1, n - 1 - k) % MOD);
    }
};
// ---- tests ----
long long brute(int n, int m, int k) {
    vector<int> a(n, 0); long long cnt = 0;
    while (true) { int e = 0; for (int i = 1; i < n; i++) e += a[i] == a[i - 1]; cnt += e == k;
        int i = 0; while (i < n && ++a[i] == m) a[i++] = 0; if (i == n) break; }
    return cnt;
}
int main() {
    Solution sol; bool ok = true;
    ok &= sol.countGoodArrays(3, 2, 1) == 4;
    ok &= sol.countGoodArrays(4, 2, 2) == 6;
    ok &= sol.countGoodArrays(5, 2, 0) == 2;
    for (int n = 1; n <= 6; n++) for (int m = 1; m <= 4; m++) for (int k = 0; k < n; k++)
        if (sol.countGoodArrays(n, m, k) != brute(n, m, k)) { ok = false; cout << n << m << k << "\n"; }
    puts(ok ? "OK 3405" : "FAIL 3405");
}
