// LC 2507 Smallest Value After Replacing With Sum of Prime Factors
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int sumPrimeFactors(int n) {               // with multiplicity: 8 -> 2+2+2
        int s = 0;
        for (int p = 2; p * p <= n; p++)
            while (n % p == 0) { s += p; n /= p; }
        if (n > 1) s += n;                     // leftover prime factor
        return s;
    }
public:
    int smallestValue(int n) {
        while (true) {
            int s = sumPrimeFactors(n);
            if (s == n) return n;              // n is prime (or 4): it never changes again
            n = s;                             // s < n for composite n != 4, so values only shrink
        }
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    ok &= sol.smallestValue(15) == 5;
    ok &= sol.smallestValue(3) == 3;
    ok &= sol.smallestValue(4) == 4;
    for (int n = 2; n <= 100000 && ok; n++) { int r = sol.smallestValue(n); if (r < 2 || r > n) ok = false; }
    puts(ok ? "OK 2507" : "FAIL 2507");
}
