// LC 1954 Minimum Garden Perimeter to Collect Enough Apples
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minimumPerimeter(long long neededApples) {
        // square with corners (+-n, +-n) holds 2n(n+1)(2n+1) apples; it grows with n, so binary search n
        auto apples = [](long long n) { return 2 * n * (n + 1) * (2 * n + 1); };
        long long lo = 1, hi = 100000;               // apples(10^5) ~ 4*10^15 >= 10^15
        while (lo < hi) {
            long long mid = (lo + hi) / 2;
            if (apples(mid) >= neededApples) hi = mid; else lo = mid + 1;
        }
        return 8 * lo;                               // side 2n, perimeter 4 * 2n
    }
};
// ---- tests ----
long long bruteApples(long long n) {
    long long s = 0;
    for (long long i = -n; i <= n; i++) for (long long j = -n; j <= n; j++) s += llabs(i) + llabs(j);
    return s;
}
int main() {
    bool ok = true;
    ok &= Solution().minimumPerimeter(1) == 8;
    ok &= Solution().minimumPerimeter(13) == 16;
    ok &= Solution().minimumPerimeter(1000000000) == 5040;
    vector<long long> table{0};
    for (int n = 1; n <= 40; n++) table.push_back(bruteApples(n));   // apples for half-side n by direct summation
    mt19937_64 rng(1954);
    for (int it = 0; it < 500 && ok; it++) {
        long long need = 1 + rng() % table.back();
        int n = 1; while (table[n] < need) n++;                        // linear search on the true counts
        if (Solution().minimumPerimeter(need) != 8LL * n) { ok = false; cout << "FAIL 1954 brute\n"; }
    }
    ok &= Solution().minimumPerimeter(1000000000000000LL) > 0;
    cout << (ok ? "OK 1954" : "FAIL 1954") << "\n";
}
