// LC 483 Smallest Good Base
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // compare 1 + k + k^2 + ... + k^(m-1) with n: returns -1 (less), 0 (equal), 1 (greater)
    int cmp(unsigned long long k, int m, unsigned long long n) {
        __int128 sum = 0, p = 1;
        for (int i = 0; i < m; i++) {
            sum += p;
            if (sum > (__int128)n) return 1;
            p *= k;
            if (p > (__int128)n) p = (__int128)n + 1;     // cap to avoid overflow; only "too big" matters
        }
        return sum == (__int128)n ? 0 : -1;
    }
public:
    string smallestGoodBase(string n) {
        unsigned long long N = stoull(n);
        // more 1-digits means a smaller base, so try the longest representations first
        for (int m = 63; m >= 3; m--) {               // m = number of 1-digits
            unsigned long long lo = 2, hi = (unsigned long long)pow((long double)N, 1.0L / (m - 1)) + 1;
            while (lo <= hi) {                        // binary search the base for this length
                unsigned long long mid = lo + (hi - lo) / 2;
                int c = cmp(mid, m, N);
                if (c == 0) return to_string(mid);
                if (c < 0) lo = mid + 1; else hi = mid - 1;
            }
        }
        return to_string(N - 1);                      // "11" in base N-1 always works
    }
};
// ---- tests ----
unsigned long long brute(unsigned long long n) {
    for (unsigned long long k = 2; k < n; k++) {
        unsigned long long x = n; bool good = true;
        while (x) { if (x % k != 1) { good = false; break; } x /= k; }
        if (good) return k;
    }
    return 0;
}
int main() {
    bool ok = true;
    ok &= Solution().smallestGoodBase("13") == "3";
    ok &= Solution().smallestGoodBase("4681") == "8";
    ok &= Solution().smallestGoodBase("1000000000000000000") == "999999999999999999";
    if (!ok) cout << "FAIL 483 example\n";
    for (unsigned long long n = 3; n <= 3000 && ok; n++)
        if (Solution().smallestGoodBase(to_string(n)) != to_string(brute(n))) { ok = false; cout << "FAIL 483 brute " << n << "\n"; }
    // large values built from known representations: (k^m - 1)/(k - 1)
    mt19937_64 rng(109);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 3 + rng() % 20; unsigned long long k = 2 + rng() % 1000; __int128 s = 0, p = 1; bool fits = true;
        for (int i = 0; i < m; i++) { s += p; p *= k; if (s > (__int128)1000000000000000000LL) { fits = false; break; } }
        if (!fits) continue;
        string got = Solution().smallestGoodBase(to_string((unsigned long long)s));
        if (stoull(got) > k) { ok = false; cout << "FAIL 483 big\n"; }   // answer can't exceed a known good base
        unsigned long long g = stoull(got), x = (unsigned long long)s; while (x) { if (x % g != 1) ok = false; x /= g; }
        if (!ok) cout << "FAIL 483 big-valid\n";
    }
    if (ok) cout << "OK 483\n";
}
