// LC 600 Non-negative Integers without Consecutive Ones
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findIntegers(int n) {
        // f[k] = count of k-bit strings (leading zeros allowed) with no "11"; f follows Fibonacci
        int f[32]; f[0] = 1; f[1] = 2;
        for (int k = 2; k < 32; k++) f[k] = f[k - 1] + f[k - 2];
        int res = 0, prev = 0;
        for (int b = 30; b >= 0; b--) {
            if (n >> b & 1) {
                res += f[b];                 // put 0 here instead: lower b bits are free
                if (prev) return res;        // n itself has "11": every valid number < n already counted
                prev = 1;
            } else prev = 0;
        }
        return res + 1;                      // n itself is valid
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    ok &= sol.findIntegers(5) == 5;
    ok &= sol.findIntegers(1) == 2;
    ok &= sol.findIntegers(2) == 3;
    int cnt = 0;
    for (int n = 0; n <= 5000 && ok; n++) {
        if (!(n & (n >> 1))) cnt++;
        if (n >= 1 && sol.findIntegers(n) != cnt) ok = false;
    }
    puts(ok ? "OK 600" : "FAIL 600");
}
