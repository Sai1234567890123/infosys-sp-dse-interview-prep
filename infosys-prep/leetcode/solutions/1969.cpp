// LC 1969 Minimum Non-Zero Product of the Array Elements
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const long long MOD = 1'000'000'007LL;
    long long power(long long b, long long e) {        // fast exponentiation, e can be ~2^59
        b %= MOD; long long r = 1;
        while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
        return r;
    }
public:
    int minNonZeroProduct(int p) {
        long long mx = (1LL << p) - 1;                 // largest element 2^p - 1, left untouched
        // pair x with mx-1-x and move bits so each pair becomes (1, 2^p - 2): 2^(p-1) - 1 pairs
        long long pairs = (1LL << (p - 1)) - 1;
        return (int)(mx % MOD * power(mx - 1, pairs) % MOD);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().minNonZeroProduct(1) == 1;
    ok &= Solution().minNonZeroProduct(2) == 6;
    ok &= Solution().minNonZeroProduct(3) == 1512;
    // brute for p = 3: any arrangement of each bit column is reachable; search all of them
    {
        int rows = 7; long long best = LLONG_MAX;
        vector<int> cols;                               // masks over 7 rows with exactly 4 ones
        for (int m = 0; m < 128; m++) if (__builtin_popcount(m) == 4) cols.push_back(m);
        for (int a : cols) for (int b : cols) for (int c : cols) {
            long long prod = 1;
            for (int r = 0; r < rows; r++) prod *= ((a >> r & 1) << 2) | ((b >> r & 1) << 1) | (c >> r & 1);
            if (prod > 0) best = min(best, prod);
        }
        ok &= best == Solution().minNonZeroProduct(3);
    }
    ok &= Solution().minNonZeroProduct(60) >= 0;         // runs without overflow for the largest p
    cout << (ok ? "OK 1969" : "FAIL 1969") << "\n";
}
