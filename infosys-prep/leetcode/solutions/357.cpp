// LC 357 Count Numbers with Unique Digits
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countNumbersWithUniqueDigits(int n) {
        if (n == 0) return 1;                 // only the number 0
        int total = 10, cur = 9;              // all 1-digit numbers (0..9)
        for (int len = 2; len <= min(n, 10); len++) {
            cur *= (11 - len);                // first digit 9 ways, then 9, 8, 7, ... choices
            total += cur;                     // exactly-len-digit numbers with distinct digits
        }
        return total;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    if (Solution().countNumbersWithUniqueDigits(2) != 91) { ok = false; cout << "FAIL 357 ex1\n"; }
    if (Solution().countNumbersWithUniqueDigits(0) != 1) { ok = false; cout << "FAIL 357 ex2\n"; }
    for (int n = 0; n <= 6; n++) {           // brute: check every number below 10^n
        int lim = 1; for (int i = 0; i < n; i++) lim *= 10;
        int c = 0;
        for (int x = 0; x < lim; x++) { int seen = 0, y = x; bool u = true; do { int d = y % 10; if (seen >> d & 1) u = false; seen |= 1 << d; y /= 10; } while (y); c += u; }
        if (Solution().countNumbersWithUniqueDigits(n) != c) { ok = false; cout << "FAIL 357 brute " << n << "\n"; }
    }
    if (ok) cout << "OK 357\n";
}
