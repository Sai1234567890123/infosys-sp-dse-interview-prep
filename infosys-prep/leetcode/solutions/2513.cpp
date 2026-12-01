// LC 2513 Minimize the Maximum of Two Arrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimizeSet(int divisor1, int divisor2, int uniqueCnt1, int uniqueCnt2) {
        long long l = (long long)divisor1 / __gcd(divisor1, divisor2) * divisor2; // lcm
        // feasible(x): using 1..x we can fill both arrays
        auto ok = [&](long long x) {
            long long a = x - x / divisor1;            // usable by arr1
            long long b = x - x / divisor2;            // usable by arr2
            long long both = x - x / l;                // usable by at least one array
            return a >= uniqueCnt1 && b >= uniqueCnt2 && both >= (long long)uniqueCnt1 + uniqueCnt2;
        };
        long long lo = 1, hi = 4e9;                    // answer is monotone in x
        while (lo < hi) {
            long long mid = (lo + hi) / 2;
            if (ok(mid)) hi = mid; else lo = mid + 1;
        }
        return lo;
    }
};
// ---- tests ----
// brute: smallest x such that 1..x can be split (each number to arr1, arr2 or unused)
int brute(int d1, int d2, int c1, int c2) {
    for (int x = 1;; x++) {
        int tot = 1; for (int i = 0; i < x; i++) tot *= 3;
        for (int m = 0; m < tot; m++) {
            int t = m, a = 0, b = 0; bool good = true;
            for (int v = 1; v <= x; v++, t /= 3) {
                if (t % 3 == 1) { if (v % d1 == 0) good = false; a++; }
                if (t % 3 == 2) { if (v % d2 == 0) good = false; b++; }
            }
            if (good && a >= c1 && b >= c2) return x;
        }
    }
}
int main() {
    bool ok = true;
    auto chk = [&](int a, int b, int c, int d, int e) { if (Solution().minimizeSet(a, b, c, d) != e) ok = false, cout << "FAIL 2513 ex\n"; };
    chk(2,7,1,3,4); chk(3,5,2,1,3); chk(2,4,8,2,15);
    mt19937 rng(19);
    for (int t = 0; t < 200; t++) {
        int d1 = rng()%4+2, d2 = rng()%4+2, c1 = rng()%3+1, c2 = rng()%3+1;
        if (Solution().minimizeSet(d1, d2, c1, c2) != brute(d1, d2, c1, c2)) { ok = false; cout << "FAIL 2513 brute\n"; break; }
    }
    if (ok) cout << "OK 2513\n";
}
