// LC 50 Pow(x, n)
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    double myPow(double x, int n) {
        long long e = n;                 // use 64 bits: -n overflows int when n = -2^31
        if (e < 0) { x = 1 / x; e = -e; }
        double result = 1;
        while (e > 0) {                  // binary exponentiation: x^e = product of x^(2^i) for set bits i
            if (e & 1) result *= x;
            x *= x;                      // x, x^2, x^4, x^8, ...
            e >>= 1;
        }
        return result;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto close = [](double a, double b) { return fabs(a - b) <= 1e-9 * max(1.0, fabs(b)); };
    auto check = [&](double x, int n, double exp, const char* name) {
        double r = Solution().myPow(x, n); if (!close(r, exp)) { ok = false; cout << name << " got " << r << " exp " << exp << "\n"; }
    };
    check(2.0, 10, 1024.0, "ex1");
    check(2.1, 3, 9.261, "ex2");
    check(2.0, -2, 0.25, "ex3");
    check(1.0, INT_MIN, 1.0, "intmin");
    check(-1.0, INT_MIN, 1.0, "intmin2");
    check(2.0, INT_MIN, 0.0, "tiny");
    mt19937 rng(50);
    for (int it = 0; it < 2000 && ok; it++) {
        double x = ((int)(rng() % 4000) - 2000) / 1000.0; if (x == 0) continue;
        int n = (int)(rng() % 41) - 20;
        double e = pow(x, n); if (fabs(e) > 1e4) continue;   // constraint: |x^n| <= 10^4
        check(x, n, e, "brute");
    }
    cout << (ok ? "OK 50" : "FAIL 50") << "\n";
}
