// LC 172 Factorial Trailing Zeroes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int trailingZeroes(int n) {
        // each zero needs a factor 2*5; 2s are plentiful, so count factors of 5 in n!
        // multiples of 5 give one, of 25 one more, of 125 one more, ...
        int cnt = 0;
        while (n > 0) { n /= 5; cnt += n; }
        return cnt;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int n, int exp) { int r = Solution().trailingZeroes(n); if (r != exp) { ok = false; printf("FAIL 172 n=%d got %d exp %d\n", n, r, exp); } };
    chk(3, 0); chk(5, 1); chk(0, 0);
    int c = 0;   // brute: add the exponent of 5 of every i
    for (int i = 1; i <= 10000; i++) { for (int x = i; x % 5 == 0; x /= 5) c++; chk(i, c); }
    if (ok) puts("OK 172");
}
