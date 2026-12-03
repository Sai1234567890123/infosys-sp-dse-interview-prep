// LC 1201 Ugly Number III
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        auto lcm = [](long long x, long long y) { return x / __gcd(x, y) * y; };
        long long ab = lcm(a, b), ac = lcm(a, c), bc = lcm(b, c), abc = lcm(ab, c);
        // count(x) = how many numbers in [1, x] are divisible by a, b or c (inclusion-exclusion)
        auto count = [&](long long x) { return x/a + x/b + x/c - x/ab - x/ac - x/bc + x/abc; };
        long long lo = 1, hi = 2e9;
        while (lo < hi) {                       // smallest x with count(x) >= n
            long long mid = (lo + hi) / 2;
            if (count(mid) >= n) hi = mid; else lo = mid + 1;
        }
        return lo;
    }
};
// ---- tests ----
int brute(int n, int a, int b, int c) { for (int x = 1; ; x++) if (x % a == 0 || x % b == 0 || x % c == 0) if (--n == 0) return x; }
int main() {
    bool ok = true;
    ok &= Solution().nthUglyNumber(3, 2, 3, 5) == 4;
    ok &= Solution().nthUglyNumber(4, 2, 3, 4) == 6;
    ok &= Solution().nthUglyNumber(5, 2, 11, 13) == 10;
    ok &= Solution().nthUglyNumber(1000000000, 2, 217983653, 336916467) == 1999999984;
    mt19937 rng(1201);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 50, a = 1 + rng() % 12, b = 1 + rng() % 12, c = 1 + rng() % 12;
        if (Solution().nthUglyNumber(n, a, b, c) != brute(n, a, b, c)) { ok = false; cout << "FAIL 1201 brute\n"; }
    }
    cout << (ok ? "OK 1201" : "FAIL 1201") << "\n";
}
