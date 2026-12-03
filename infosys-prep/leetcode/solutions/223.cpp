// LC 223 Rectangle Area
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int computeArea(int ax1, int ay1, int ax2, int ay2, int bx1, int by1, int bx2, int by2) {
        int areaA = (ax2 - ax1) * (ay2 - ay1);
        int areaB = (bx2 - bx1) * (by2 - by1);
        int w = max(0, min(ax2, bx2) - max(ax1, bx1));   // overlap width (0 if disjoint)
        int h = max(0, min(ay2, by2) - max(ay1, by1));   // overlap height
        return areaA + areaB - w * h;                    // inclusion-exclusion
    }
};
// ---- tests ----
int brute(int ax1, int ay1, int ax2, int ay2, int bx1, int by1, int bx2, int by2) {
    int c = 0;
    for (int x = -10; x < 10; x++) for (int y = -10; y < 10; y++)
        if ((x >= ax1 && x < ax2 && y >= ay1 && y < ay2) || (x >= bx1 && x < bx2 && y >= by1 && y < by2)) c++;
    return c;
}
int main() {
    bool ok = true;
    ok &= Solution().computeArea(-3,0,3,4,0,-1,9,2) == 45;
    ok &= Solution().computeArea(-2,-2,2,2,-2,-2,2,2) == 16;
    mt19937 rng(223);
    for (int it = 0; it < 500 && ok; it++) {
        int v[8]; for (int &x : v) x = (int)(rng() % 21) - 10;
        for (int a : {0, 1, 4, 5}) if (v[a] > v[a + 2]) swap(v[a], v[a + 2]);
        if (Solution().computeArea(v[0],v[1],v[2],v[3],v[4],v[5],v[6],v[7]) != brute(v[0],v[1],v[2],v[3],v[4],v[5],v[6],v[7])) { ok = false; cout << "FAIL 223 brute\n"; }
    }
    cout << (ok ? "OK 223" : "FAIL 223") << "\n";
}
