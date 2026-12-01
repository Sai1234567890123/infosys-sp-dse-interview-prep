// LC 233 Number of Digit One
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countDigitOne(int n) {
        long long count = 0;
        for (long long p = 1; p <= n; p *= 10) {          // p = 1, 10, 100, ... (the digit position)
            long long high = n / (p * 10), cur = n / p % 10, low = n % p;
            count += high * p;                            // full cycles: each gives p ones at this position
            if (cur == 1) count += low + 1;               // partial cycle: numbers high 1 000..low
            else if (cur > 1) count += p;                 // partial cycle covers the whole 1xxx block
        }
        return (int)count;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    ok &= sol.countDigitOne(13) == 6;
    ok &= sol.countDigitOne(0) == 0;
    long long c = 0;
    for (int x = 1; x <= 20000 && ok; x++) { for (int y = x; y; y /= 10) c += y % 10 == 1; if (sol.countDigitOne(x) != c) ok = false; }
    ok &= sol.countDigitOne(1000000000) == 900000001;
    puts(ok ? "OK 233" : "FAIL 233");
}
