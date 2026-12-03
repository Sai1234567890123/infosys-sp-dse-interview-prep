// LC 201 Bitwise AND of Numbers Range
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int rangeBitwiseAnd(int left, int right) {
        // The answer is the common binary prefix of left and right: every lower bit
        // takes both values 0 and 1 somewhere in the range.
        int shift = 0;
        while (left != right) { left >>= 1; right >>= 1; shift++; }
        return left << shift;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    if (s.rangeBitwiseAnd(5, 7) != 4) ok = false;
    if (s.rangeBitwiseAnd(0, 0) != 0) ok = false;
    if (s.rangeBitwiseAnd(1, 2147483647) != 0) ok = false;
    if (s.rangeBitwiseAnd(2147483647, 2147483647) != 2147483647) ok = false;
    mt19937 rng(18);
    for (int t = 0; t < 1000 && ok; t++) {
        int l = rng() % 5000, r = l + rng() % 300; int e = l; for (int x = l + 1; x <= r; x++) e &= x;
        if (s.rangeBitwiseAnd(l, r) != e) ok = false;
    }
    puts(ok ? "OK 201" : "FAIL 201");
}
