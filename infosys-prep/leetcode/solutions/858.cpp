// LC 858 Mirror Reflection
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int mirrorReflection(int p, int q) {
        // Unfold the mirrors: the ray goes straight until it hits a corner of the tiled rooms.
        // That happens after k = p/g east-west crossings and m = q/g rooms up (g = gcd(p,q)).
        // Only the parities of k and m matter, so strip common factors of 2 first.
        while (p % 2 == 0 && q % 2 == 0) { p /= 2; q /= 2; }
        if (p % 2 == 0) return 2;   // k even -> ray ends on the west wall -> receptor 2
        if (q % 2 == 0) return 0;   // k odd, m even -> east wall, bottom -> receptor 0
        return 1;                   // both odd -> top-right receptor
    }
};
// ---- tests ----
int brute(int p, int q) {   // walk wall to wall: each crossing moves q vertically, reflecting on top/bottom
    int x = 0, y = 0, dir = 1;   // x side: 0 = west, 1 = east
    for (int step = 0; step < 100000; step++) {
        x ^= 1;
        y += dir * q;
        if (y > p) { y = 2 * p - y; dir = -dir; }
        else if (y < 0) { y = -y; dir = -dir; }
        if (x == 1 && y == 0) return 0;
        if (x == 1 && y == p) return 1;
        if (x == 0 && y == p) return 2;
    }
    return -1;
}
int main() {
    bool ok = true;
    ok &= Solution().mirrorReflection(2, 1) == 2;
    ok &= Solution().mirrorReflection(3, 1) == 1;
    for (int p = 1; p <= 60 && ok; p++)
        for (int q = 1; q <= p && ok; q++)
            if (Solution().mirrorReflection(p, q) != brute(p, q)) { ok = false; cout << "mismatch " << p << " " << q << "\n"; }
    cout << (ok ? "OK 858" : "FAIL 858") << "\n";
}
