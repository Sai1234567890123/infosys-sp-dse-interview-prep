// LC 371 Sum of Two Integers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int getSum(int a, int b) {
        unsigned x = a, y = b;          // unsigned so the carry shift is well defined
        while (y) {
            unsigned carry = (x & y) << 1;  // positions where both bits are 1 produce a carry
            x ^= y;                          // sum without carry
            y = carry;
        }
        return (int)x;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    if (s.getSum(1, 2) != 3) ok = false;
    if (s.getSum(2, 3) != 5) ok = false;
    for (int a = -1000; a <= 1000 && ok; a += 7) for (int b = -1000; b <= 1000; b += 13) if (s.getSum(a, b) != a + b) ok = false;
    puts(ok ? "OK 371" : "FAIL 371");
}
