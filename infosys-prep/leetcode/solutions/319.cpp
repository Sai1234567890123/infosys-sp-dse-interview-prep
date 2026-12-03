// LC 319 Bulb Switcher
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int bulbSwitch(int n) {
        // bulb i is toggled once per divisor of i; only perfect squares have an odd number of divisors
        int r = (int)sqrt((double)n);
        while ((long long)r * r > n) r--;              // guard against floating-point error
        while ((long long)(r + 1) * (r + 1) <= n) r++;
        return r;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int n, int exp) { int r = Solution().bulbSwitch(n); if (r != exp) { ok = false; printf("FAIL 319 n=%d got %d exp %d\n", n, r, exp); } };
    chk(3, 1); chk(0, 0); chk(1, 1); chk(1000000000, 31622);
    for (int n = 0; n <= 300; n++) {   // brute: simulate every round
        vector<int> b(n + 1, 0); for (int i = 1; i <= n; i++) for (int j = i; j <= n; j += i) b[j] ^= 1;
        chk(n, accumulate(b.begin(), b.end(), 0));
    }
    if (ok) puts("OK 319");
}
