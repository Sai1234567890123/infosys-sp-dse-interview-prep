// LC 397 Integer Replacement
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int integerReplacement(int n) {
        long long x = n;                     // x + 1 overflows int when n = 2^31 - 1
        int steps = 0;
        while (x != 1) {
            if (x % 2 == 0) x /= 2;                      // even: halving is always best
            else if (x == 3 || x % 4 == 1) x--;          // ...01 -> ...00 (and 3 -> 2 -> 1)
            else x++;                                    // ...11 -> carry clears several 1 bits
            steps++;
        }
        return steps;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int n, int exp) {
        int got = Solution().integerReplacement(n);
        if (got != exp) { ok = false; cout << "FAIL 397 n=" << n << " got " << got << " exp " << exp << "\n"; }
    };
    chk(8, 3); chk(7, 4); chk(4, 2);
    // Brute: exact shortest paths by Bellman-style relaxation on 1..LIM (n+1 can exceed LIM only near the top).
    const int LIM = 1 << 14;
    vector<int> d(LIM + 2, 1e9); d[1] = 0;
    for (bool ch = true; ch; ) {
        ch = false;
        for (int x = 2; x <= LIM + 1; x++) {
            int best = d[x];
            if (x % 2 == 0) best = min(best, d[x / 2] + 1);
            else { best = min(best, d[x - 1] + 1); if (x + 1 <= LIM + 1) best = min(best, d[x + 1] + 1); }
            if (best < d[x]) { d[x] = best; ch = true; }
        }
    }
    for (int n = 1; n <= LIM / 2; n++) chk(n, d[n]);
    chk(INT_MAX, 32);
    cout << (ok ? "OK 397" : "FAIL 397") << "\n";
}
