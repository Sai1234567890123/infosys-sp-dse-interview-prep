// LC 2929 Distribute Candies Among Children II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long distributeCandies(int n, int limit) {
        // ways to write m = a + b + c with a, b, c >= 0 (stars and bars): C(m+2, 2)
        auto f = [](long long m) -> long long { return m < 0 ? 0 : (m + 2) * (m + 1) / 2; };
        long long L = limit + 1;   // a child over the limit gets at least limit+1: give it first, count the rest
        // inclusion-exclusion over which children break the limit
        return f(n) - 3 * f(n - L) + 3 * f(n - 2 * L) - f(n - 3 * L);
    }
};
// ---- tests ----
long long brute(int n, int lim) { long long r = 0; for (int a = 0; a <= min(n, lim); a++) { int rest = n - a; int lo = max(0, rest - lim), hi = min(rest, lim); if (lo <= hi) r += hi - lo + 1; } return r; }
int main() {
    bool ok = true;
    auto chk = [&](int n, int l, long long exp) { long long r = Solution().distributeCandies(n, l); if (r != exp) { ok = false; printf("FAIL 2929 n=%d l=%d got %lld exp %lld\n", n, l, r, exp); } };
    chk(5, 2, 3); chk(3, 3, 10);
    chk(1000000, 1000000, brute(1000000, 1000000)); chk(1000000, 400000, brute(1000000, 400000));
    mt19937 rng(25);
    for (int t = 0; t < 400; t++) { int n = rng() % 50 + 1, l = rng() % 30 + 1; chk(n, l, brute(n, l)); }
    if (ok) puts("OK 2929");
}
