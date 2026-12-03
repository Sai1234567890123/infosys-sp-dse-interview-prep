// LC 7 Reverse Integer
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int reverse(int x) {
        int r = 0;
        while (x != 0) {
            int d = x % 10;   // C++ keeps the sign: -123 % 10 == -3
            x /= 10;
            // check overflow BEFORE r * 10 + d (no 64-bit allowed)
            if (r > INT_MAX / 10 || (r == INT_MAX / 10 && d > 7)) return 0;
            if (r < INT_MIN / 10 || (r == INT_MIN / 10 && d < -8)) return 0;
            r = r * 10 + d;
        }
        return r;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int x, int exp) { int r = Solution().reverse(x); if (r != exp) { ok = false; printf("FAIL 7 x=%d got %d exp %d\n", x, r, exp); } };
    chk(123, 321); chk(-123, -321); chk(120, 21); chk(0, 0); chk(INT_MAX, 0); chk(INT_MIN, 0); chk(1463847412, 2147483641); chk(-1463847412, -2147483641);
    mt19937 rng(26);
    for (int t = 0; t < 2000; t++) {   // brute with 64-bit and strings
        int x = (int)rng(); string s = to_string(llabs((long long)x)); std::reverse(s.begin(), s.end());
        long long v = stoll(s) * (x < 0 ? -1 : 1); chk(x, (v > INT_MAX || v < INT_MIN) ? 0 : (int)v);
    }
    if (ok) puts("OK 7");
}
