// LC 29 Divide Two Integers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int divide(int dividend, int divisor) {
        if (dividend == INT_MIN && divisor == -1) return INT_MAX;   // only overflowing case
        bool neg = (dividend < 0) != (divisor < 0);
        long long a = llabs((long long)dividend), b = llabs((long long)divisor);
        long long q = 0;
        // subtract the largest b * 2^s that still fits, from the top bit down
        for (int s = 31; s >= 0; s--) {
            if ((b << s) <= a) { a -= (b << s); q += (1LL << s); }
        }
        return neg ? -q : q;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    if (s.divide(10, 3) != 3) ok = false;
    if (s.divide(7, -3) != -2) ok = false;
    if (s.divide(INT_MIN, -1) != INT_MAX) ok = false;
    if (s.divide(INT_MIN, 1) != INT_MIN) ok = false;
    if (s.divide(INT_MIN, INT_MIN) != 1) ok = false;
    mt19937 rng(2);
    for (int t = 0; t < 2000 && ok; t++) {
        int a = (int)rng(), b = (int)rng(); if (t % 3 == 0) b = (int)(rng() % 200) - 100; if (b == 0) b = 7;
        long long e = (long long)a / b; if (e > INT_MAX) e = INT_MAX;
        if (s.divide(a, b) != e) { ok = false; printf("a=%d b=%d\n", a, b); }
    }
    puts(ok ? "OK 29" : "FAIL 29");
}
