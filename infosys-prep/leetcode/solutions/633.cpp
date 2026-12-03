// LC 633 Sum of Square Numbers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool judgeSquareSum(int c) {
        long long a = 0, b = (long long)sqrtl(c);
        while (b * b > c) b--;                    // guard against sqrt rounding
        while (a <= b) {                          // two pointers on the sorted squares 0^2..b^2
            long long s = a * a + b * b;          // long long: b*b alone is near 2^31
            if (s == c) return true;
            if (s < c) a++;
            else b--;
        }
        return false;
    }
};
// ---- tests ----
bool brute(int c) {
    for (long long a = 0; a * a <= c; a++) for (long long b = a; a * a + b * b <= c; b++) if (a * a + b * b == c) return true;
    return false;
}
int main() {
    bool ok = true;
    vector<pair<int, bool>> tests = {{5, true}, {3, false}, {0, true}, {2147483647, false}, {2147395600, true}};
    for (auto& [c, exp] : tests) {
        bool got = Solution().judgeSquareSum(c);
        if (got != exp) { ok = false; cout << "FAIL 633 c=" << c << "\n"; }
    }
    for (int c = 0; c <= 3000 && ok; c++)
        if (Solution().judgeSquareSum(c) != brute(c)) { ok = false; cout << "FAIL 633 brute c=" << c << "\n"; }
    if (ok) cout << "OK 633\n";
}
