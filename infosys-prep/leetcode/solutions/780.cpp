// LC 780 Reaching Points
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool reachingPoints(int sx, int sy, int tx, int ty) {
        // walk backwards: the parent of (x, y) is unique, the larger coordinate minus the smaller
        while (tx >= sx && ty >= sy) {
            if (tx == ty) break;                         // no parent (both would be 0)
            if (tx > ty) {
                if (ty > sy) tx %= ty;                   // subtract ty many times at once
                else return (tx - sx) % ty == 0;         // ty is fixed at sy: tx must step down to sx
            } else {
                if (tx > sx) ty %= tx;
                else return (ty - sy) % tx == 0;
            }
        }
        return tx == sx && ty == sy;
    }
};
// ---- tests ----
bool brute(int sx, int sy, int tx, int ty) {
    if (sx > tx || sy > ty) return false;
    if (sx == tx && sy == ty) return true;
    return brute(sx, sx + sy, tx, ty) || brute(sx + sy, sy, tx, ty);
}
int main() {
    bool ok = true;
    ok &= Solution().reachingPoints(1, 1, 3, 5) == true;
    ok &= Solution().reachingPoints(1, 1, 2, 2) == false;
    ok &= Solution().reachingPoints(1, 1, 1, 1) == true;
    ok &= Solution().reachingPoints(1, 1, 1000000000, 1) == true;
    ok &= Solution().reachingPoints(3, 7, 3, 1000000000) == ((1000000000 - 7) % 3 == 0);
    mt19937 rng(38);
    for (int it = 0; it < 800 && ok; it++) {
        int sx = 1 + rng() % 6, sy = 1 + rng() % 6, tx = 1 + rng() % 30, ty = 1 + rng() % 30;
        if (Solution().reachingPoints(sx, sy, tx, ty) != brute(sx, sy, tx, ty)) ok = false;
    }
    cout << (ok ? "OK 780" : "FAIL 780") << "\n";
}
