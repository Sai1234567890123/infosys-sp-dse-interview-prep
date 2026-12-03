// LC 788 Rotated Digits
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int rotatedDigits(int n) {
        int cnt = 0;
        for (int x = 1; x <= n; x++) {
            bool valid = true, changes = false;
            for (int y = x; y > 0; y /= 10) {
                int d = y % 10;
                if (d == 3 || d == 4 || d == 7) valid = false;           // no rotated form
                if (d == 2 || d == 5 || d == 6 || d == 9) changes = true; // rotates to a different digit
            }
            if (valid && changes) cnt++;   // 0,1,8 stay the same, so at least one changer is needed
        }
        return cnt;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int n, int exp) { int r = Solution().rotatedDigits(n); if (r != exp) { ok = false; printf("FAIL 788 got %d exp %d\n", r, exp); } };
    chk(10, 4); chk(1, 0); chk(2, 1);
    // brute: actually rotate the number and compare
    int rot[10] = {0, 1, 5, -1, -1, 2, 9, -1, 8, 6}; int c = 0;
    for (int x = 1; x <= 10000; x++) {
        string s = to_string(x), r; bool v = true; for (char ch : s) { int d = rot[ch - '0']; if (d < 0) v = false; else r += char('0' + d); }
        if (v && r != s) c++;
        if (x % 97 == 0 || x == 10000) chk(x, c);
    }
    if (ok) puts("OK 788");
}
