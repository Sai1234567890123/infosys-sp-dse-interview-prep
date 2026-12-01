// LC 264 Ugly Number II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int nthUglyNumber(int n) {
        vector<int> u(n);
        u[0] = 1;
        int i2 = 0, i3 = 0, i5 = 0;   // next ugly number to multiply by 2, 3, 5
        for (int i = 1; i < n; i++) {
            int a = u[i2] * 2, b = u[i3] * 3, c = u[i5] * 5;
            u[i] = min({a, b, c});
            // advance every pointer that produced the minimum (avoids duplicates like 6 = 2*3 = 3*2)
            if (u[i] == a) i2++;
            if (u[i] == b) i3++;
            if (u[i] == c) i5++;
        }
        return u[n - 1];
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    if (Solution().nthUglyNumber(10) != 12) { ok = false; printf("FAIL 264 n=10\n"); }
    if (Solution().nthUglyNumber(1) != 1) { ok = false; printf("FAIL 264 n=1\n"); }
    // brute: check numbers one by one
    vector<int> b; for (int x = 1; b.size() < 600; x++) { int y = x; for (int p : {2,3,5}) while (y % p == 0) y /= p; if (y == 1) b.push_back(x); }
    for (int n = 1; n <= 600; n++) if (Solution().nthUglyNumber(n) != b[n-1]) { ok = false; printf("FAIL 264 brute n=%d\n", n); break; }
    if (Solution().nthUglyNumber(1690) != 2123366400) { ok = false; printf("FAIL 264 n=1690\n"); }
    if (ok) printf("OK 264\n");
}
