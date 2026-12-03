// LC 2429 Minimize XOR
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimizeXor(int num1, int num2) {
        int need = __builtin_popcount(num2), x = 0;
        for (int b = 30; b >= 0 && need > 0; b--)      // first cancel num1's high bits
            if (num1 >> b & 1) { x |= 1 << b; need--; }
        for (int b = 0; b <= 30 && need > 0; b++)      // then fill the lowest free bits
            if (!(x >> b & 1)) { x |= 1 << b; need--; }
        return x;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int a, int b, int exp) { int r = Solution().minimizeXor(a, b); if (r != exp) { ok = false; printf("FAIL 2429 %d %d got %d exp %d\n", a, b, r, exp); } };
    chk(3, 5, 3); chk(1, 12, 3);
    for (int a = 1; a < 64; a++) for (int b = 1; b < 64; b++) {
        int best = -1; for (int x = 1; x < 256; x++) if (__builtin_popcount(x) == __builtin_popcount(b) && (best < 0 || (x ^ a) < (best ^ a))) best = x;
        chk(a, b, best);
    }
    if (ok) puts("OK 2429");
}
