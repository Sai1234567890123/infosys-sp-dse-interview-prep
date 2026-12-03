// LC 1318 Minimum Flips to Make a OR b Equal to c
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minFlips(int a, int b, int c) {
        int flips = 0;
        for (int i = 0; i < 31; i++) {          // bits are independent
            int x = (a >> i) & 1, y = (b >> i) & 1, z = (c >> i) & 1;
            if (z == 1) flips += (x | y) ? 0 : 1;   // need at least one 1: flip one bit
            else flips += x + y;                     // need both 0: flip every 1
        }
        return flips;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    if (s.minFlips(2, 6, 5) != 3) ok = false;
    if (s.minFlips(4, 2, 7) != 1) ok = false;
    if (s.minFlips(1, 2, 3) != 0) ok = false;
    for (int a = 1; a < 16 && ok; a++) for (int b = 1; b < 16; b++) for (int c = 1; c < 16; c++) {
        int e = INT_MAX;
        for (int x = 0; x < 16; x++) for (int y = 0; y < 16; y++) if ((x | y) == c) e = min(e, __builtin_popcount(x ^ a) + __builtin_popcount(y ^ b));
        if (s.minFlips(a, b, c) != e) ok = false;
    }
    puts(ok ? "OK 1318" : "FAIL 1318");
}
