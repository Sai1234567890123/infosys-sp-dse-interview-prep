// LC 3021 Alice and Bob Playing Flower Game
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long flowerGame(int n, int m) {
        // the game always lasts x+y turns and Alice moves first, so she takes the last flower iff x+y is odd
        // odd sum = (odd x, even y) or (even x, odd y), which is exactly floor(n*m/2) pairs
        return (long long)n * m / 2;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int n, int m, long long exp) { long long r = Solution().flowerGame(n, m); if (r != exp) { ok = false; printf("FAIL 3021 got %lld exp %lld\n", r, exp); } };
    chk(3, 2, 3); chk(1, 1, 0); chk(100000, 100000, 5000000000LL);
    for (int n = 1; n <= 30; n++) for (int m = 1; m <= 30; m++) {   // brute: count odd-sum pairs
        long long c = 0; for (int x = 1; x <= n; x++) for (int y = 1; y <= m; y++) c += (x + y) % 2; chk(n, m, c);
    }
    if (ok) puts("OK 3021");
}
