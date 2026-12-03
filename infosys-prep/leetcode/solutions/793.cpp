// LC 793 Preimage Size of Factorial Zeroes Function
#include <bits/stdc++.h>
using namespace std;
class Solution {
    long long zeros(long long x) {                  // trailing zeros of x! = x/5 + x/25 + x/125 + ...
        long long z = 0;
        while (x) { x /= 5; z += x; }
        return z;
    }
    long long firstAtLeast(long long k) {           // smallest x with zeros(x) >= k (zeros is non-decreasing)
        long long lo = 0, hi = 5 * (k + 1);         // zeros(5(k+1)) >= k+1
        while (lo < hi) {
            long long mid = (lo + hi) / 2;
            if (zeros(mid) >= k) hi = mid; else lo = mid + 1;
        }
        return lo;
    }
public:
    int preimageSizeFZF(int k) {
        // zeros(x) only changes at multiples of 5, so each reachable value is hit by exactly 5 numbers
        return (int)(firstAtLeast((long long)k + 1) - firstAtLeast(k));   // 5 or 0
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().preimageSizeFZF(0) == 5;
    ok &= Solution().preimageSizeFZF(5) == 0;
    ok &= Solution().preimageSizeFZF(3) == 5;
    if (!ok) cout << "FAIL 793 example\n";
    // brute: count x directly for small k
    map<long long, int> cnt; long long z = 0;
    for (long long x = 0; x <= 20000; x++) {
        if (x > 0) { long long y = x; while (y % 5 == 0) { z++; y /= 5; } }   // zeros(x) = zeros(x-1) + v5(x)
        cnt[z]++;
    }
    for (int k = 0; k <= 4000 && ok; k++)
        if (Solution().preimageSizeFZF(k) != cnt[k]) { ok = false; cout << "FAIL 793 brute " << k << "\n"; }
    int big = Solution().preimageSizeFZF(1000000000);   // largest k: must run fast and give 0 or 5
    ok &= (big == 5 || big == 0);
    if (ok) cout << "OK 793\n";
}
