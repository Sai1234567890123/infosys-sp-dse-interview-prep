// LC 2457 Minimum Addition to Make Integer Beautiful
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long makeIntegerBeautiful(long long n, int target) {
        auto digitSum = [](long long v) { int s = 0; while (v) { s += v % 10; v /= 10; } return s; };
        long long m = n, p = 10;
        // adding less than "round up to the next multiple of p" cannot lower the digit sum
        // enough, so round up the lowest nonzero digits one place at a time
        while (digitSum(m) > target) {
            m = (m / p + 1) * p;   // zero out the last digits and carry 1
            p *= 10;
        }
        return m - n;
    }
};
// ---- tests ----
long long brute(long long n, int t) { auto ds = [](long long v) { int s = 0; while (v) { s += v % 10; v /= 10; } return s; }; long long x = 0; while (ds(n + x) > t) x++; return x; }
int main() {
    bool ok = true;
    auto chk = [&](long long n, int t, long long exp) { long long r = Solution().makeIntegerBeautiful(n, t); if (r != exp) { ok = false; printf("FAIL 2457 n=%lld t=%d got %lld exp %lld\n", n, t, r, exp); } };
    chk(16, 6, 4); chk(467, 6, 33); chk(1, 1, 0);
    chk(1000000000000LL, 1, 0); chk(999999999999LL, 1, 1);
    mt19937 rng(16);
    for (int t = 0; t < 400; t++) { long long n = rng() % 20000 + 1; int tg = rng() % 20 + 1; chk(n, tg, brute(n, tg)); }
    if (ok) puts("OK 2457");
}
