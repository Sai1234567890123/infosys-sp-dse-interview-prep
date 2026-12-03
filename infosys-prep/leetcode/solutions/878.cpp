// LC 878 Nth Magical Number
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int nthMagicalNumber(int n, int a, int b) {
        const long long MOD = 1e9 + 7;
        long long l = (long long)a / __gcd(a, b) * b;          // lcm(a, b)
        long long lo = 1, hi = (long long)n * min(a, b);       // the n-th multiple of min(a,b) is always enough
        while (lo < hi) {                                      // smallest x with count(x) >= n
            long long mid = lo + (hi - lo) / 2;
            long long cnt = mid / a + mid / b - mid / l;       // inclusion-exclusion
            if (cnt >= n) hi = mid; else lo = mid + 1;
        }
        return (int)(lo % MOD);
    }
};
// ---- tests ----
long long brute(int n, int a, int b) {
    for (long long x = 1;; x++) if (x % a == 0 || x % b == 0) if (--n == 0) return x;
}
int main() {
    bool ok = true;
    ok &= Solution().nthMagicalNumber(1, 2, 3) == 2;
    ok &= Solution().nthMagicalNumber(4, 2, 3) == 6;
    mt19937 rng(878);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 200, a = 2 + rng() % 30, b = 2 + rng() % 30;
        if (Solution().nthMagicalNumber(n, a, b) != brute(n, a, b)) { ok = false; cout << "FAIL 878 brute\n"; }
    }
    ok &= Solution().nthMagicalNumber(1000000000, 40000, 40000) == 999720007;   // 4e13 mod 1e9+7
    cout << (ok ? "OK 878" : "FAIL 878") << "\n";
}
