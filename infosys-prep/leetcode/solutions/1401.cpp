// LC 1401 Circle and Rectangle Overlapping
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool checkOverlap(int radius, int xCenter, int yCenter, int x1, int y1, int x2, int y2) {
        // closest point of the rectangle to the center: clamp the center into the rectangle
        long long cx = clamp(xCenter, x1, x2), cy = clamp(yCenter, y1, y2);
        long long dx = cx - xCenter, dy = cy - yCenter;
        return dx * dx + dy * dy <= (long long)radius * radius;   // touching counts as overlap
    }
};
// ---- tests ----
bool brute(int r, int xc, int yc, int x1, int y1, int x2, int y2) {   // sample rectangle points on a fine grid
    for (int i = 0; i <= 4 * (x2 - x1); i++) for (int j = 0; j <= 4 * (y2 - y1); j++) {
        double x = x1 + i / 4.0, y = y1 + j / 4.0;
        if ((x - xc) * (x - xc) + (y - yc) * (y - yc) <= (double)r * r + 1e-9) return true;
    }
    return false;
}
int main() {
    bool ok = true;
    ok &= Solution().checkOverlap(1, 0, 0, 1, -1, 3, 1) == true;
    ok &= Solution().checkOverlap(1, 1, 1, 1, -3, 2, -1) == false;
    ok &= Solution().checkOverlap(1, 0, 0, -1, 0, 0, 1) == true;
    mt19937 rng(1401);
    for (int it = 0; it < 500 && ok; it++) {
        // integer inputs: the closest point is a lattice point, so sampling quarter points is exact enough
        int r = 1 + rng() % 4, xc = (int)(rng() % 13) - 6, yc = (int)(rng() % 13) - 6;
        int x1 = (int)(rng() % 13) - 6, x2 = x1 + 1 + rng() % 4, y1 = (int)(rng() % 13) - 6, y2 = y1 + 1 + rng() % 4;
        if (Solution().checkOverlap(r, xc, yc, x1, y1, x2, y2) != brute(r, xc, yc, x1, y1, x2, y2)) { ok = false; cout << "FAIL 1401 brute\n"; }
    }
    cout << (ok ? "OK 1401" : "FAIL 1401") << "\n";
}
