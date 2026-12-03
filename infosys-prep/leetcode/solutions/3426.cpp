// LC 3426 Manhattan Distances of All Arrangements of Pieces
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const long long MOD = 1e9 + 7;
    long long pw(long long b, long long e) { long long r = 1; b %= MOD; for (; e; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD; return r; }
public:
    int distanceSum(int m, int n, int k) {
        long long cells = (long long)m * n;
        // sum of |dx| over all unordered cell pairs: a row gap d appears (m-d) times per pair of columns (n*n)
        long long sx = 0, sy = 0;
        for (long long d = 1; d < m; d++) sx = (sx + d * (m - d)) % MOD;
        for (long long d = 1; d < n; d++) sy = (sy + d * (n - d)) % MOD;
        long long pairDist = (sx * (n * (long long)n % MOD) + sy * (m * (long long)m % MOD)) % MOD;
        // each fixed pair of cells is in C(cells-2, k-2) arrangements (choose the other pieces)
        vector<long long> f(cells + 1, 1);
        for (long long i = 1; i <= cells; i++) f[i] = f[i - 1] * i % MOD;
        long long c = f[cells - 2] * pw(f[k - 2], MOD - 2) % MOD * pw(f[cells - k], MOD - 2) % MOD;
        return (int)(pairDist * c % MOD);
    }
};
// ---- tests ----
long long brute(int m, int n, int k) {
    int c = m * n; long long s = 0;
    for (int mask = 0; mask < (1 << c); mask++) { if (__builtin_popcount(mask) != k) continue;
        for (int a = 0; a < c; a++) if (mask >> a & 1) for (int b = a + 1; b < c; b++) if (mask >> b & 1)
            s += abs(a / n - b / n) + abs(a % n - b % n); }
    return s % 1000000007;
}
int main() {
    Solution sol; bool ok = true;
    ok &= sol.distanceSum(2, 2, 2) == 8;
    ok &= sol.distanceSum(1, 4, 3) == 20;
    for (int m = 1; m <= 4; m++) for (int n = 1; n <= 4; n++) for (int k = 2; k <= m * n; k++)
        if (sol.distanceSum(m, n, k) != brute(m, n, k)) ok = false;
    puts(ok ? "OK 3426" : "FAIL 3426");
}
