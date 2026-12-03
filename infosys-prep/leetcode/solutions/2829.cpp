// LC 2829 Determine the Minimum Sum of a k-avoiding Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumSum(int n, int k) {
        int m = min(n, k / 2);                     // take 1..m (pairs (a, k-a): keep the smaller one)
        int sum = m * (m + 1) / 2;
        int rest = n - m;                          // remaining numbers start at k, k+1, ...
        sum += rest * k + rest * (rest - 1) / 2;
        return sum;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int n, int k, int exp) { int r = Solution().minimumSum(n, k); if (r != exp) { ok = false; printf("FAIL 2829 n=%d k=%d got %d exp %d\n", n, k, r, exp); } };
    chk(5, 4, 18); chk(2, 6, 3);
    for (int n = 1; n <= 6; n++) for (int k = 1; k <= 8; k++) {   // brute: all subsets of 1..14
        int best = INT_MAX;
        for (int s = 0; s < (1 << 14); s++) if (__builtin_popcount(s) == n) {
            bool good = true; int sum = 0;
            for (int a = 1; a <= 14; a++) if (s >> (a - 1) & 1) { sum += a; int b = k - a; if (b >= 1 && b <= 14 && b != a && (s >> (b - 1) & 1)) good = false; }
            if (good) best = min(best, sum);
        }
        chk(n, k, best);
    }
    if (ok) puts("OK 2829");
}
