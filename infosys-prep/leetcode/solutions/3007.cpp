// LC 3007 Maximum Number That Sum of the Prices Is Less Than or Equal to K
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // total price of 1..num, stopping early once it exceeds k (avoids overflow)
    long long accumulated(long long num, int x, long long k) {
        long long total = 0;
        for (int b = x - 1; b < 62; b += x) {            // bit positions x, 2x, ... (1-indexed)
            long long block = 1LL << (b + 1), halfBlock = 1LL << b;
            if (halfBlock > num) break;
            long long full = (num + 1) / block;          // complete 0/1 cycles of this bit in [0, num]
            long long rem = (num + 1) % block;
            total += full * halfBlock + max(0LL, rem - halfBlock);   // numbers with bit b set
            if (total > k) return total;
        }
        return total;
    }
public:
    long long findMaximumNumber(long long k, int x) {
        // every block of 2^x numbers costs at least 2^(x-1), so (k+1) << x is surely too expensive
        long long lo = 0, hi = (k + 1) << x;
        while (lo < hi) {                                // largest num with accumulated price <= k
            long long mid = lo + (hi - lo + 1) / 2;
            if (accumulated(mid, x, k) <= k) lo = mid; else hi = mid - 1;
        }
        return lo;
    }
};
// ---- tests ----
long long brute(long long k, int x) {
    long long acc = 0, num = 0;
    while (true) {
        long long nx = num + 1; int p = 0;
        for (int b = x - 1; b < 62; b += x) if (nx >> b & 1) p++;
        if (acc + p > k) return num;
        acc += p; num = nx;
    }
}
int main() {
    bool ok = true;
    ok &= Solution().findMaximumNumber(9, 1) == 6;
    ok &= Solution().findMaximumNumber(7, 2) == 9;
    if (!ok) cout << "FAIL 3007 examples\n";
    mt19937 rng(3007);
    for (int it = 0; it < 400 && ok; it++) {
        long long k = 1 + rng() % 3000; int x = 1 + rng() % 8;
        if (Solution().findMaximumNumber(k, x) != brute(k, x)) { ok = false; cout << "FAIL 3007 brute " << k << " " << x << "\n"; }
    }
    // extreme inputs must not overflow: answer should be monotone in k
    for (int x = 1; x <= 8 && ok; x++) ok &= Solution().findMaximumNumber(1000000000000000LL, x) >= Solution().findMaximumNumber(999999999999999LL, x);
    cout << (ok ? "OK 3007" : "FAIL 3007") << "\n";
}
