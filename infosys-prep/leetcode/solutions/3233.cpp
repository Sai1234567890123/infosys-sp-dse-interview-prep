// LC 3233 Find the Count of Numbers Which Are Not Special
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int nonSpecialCount(int l, int r) {
        // Exactly 2 proper divisors <=> exactly 3 divisors <=> x = p*p for a prime p.
        int lim = (int)sqrt((double)r) + 1;
        vector<bool> comp(lim + 1, false);
        comp[0] = comp[1] = true;
        for (int i = 2; i * i <= lim; i++)
            if (!comp[i]) for (int j = i * i; j <= lim; j += i) comp[j] = true;
        int special = 0;
        for (long long p = 2; p <= lim; p++)
            if (!comp[p] && p * p >= l && p * p <= r) special++;
        return (r - l + 1) - special;
    }
};
// ---- tests ----
int brute(int l, int r) {
    int c = 0;
    for (int x = l; x <= r; x++) { int d = 0; for (int y = 1; y < x; y++) if (x % y == 0) d++; if (d != 2) c++; }
    return c;
}
int main() {
    bool ok = true;
    ok &= Solution().nonSpecialCount(5, 7) == 3;
    ok &= Solution().nonSpecialCount(4, 16) == 11;
    mt19937 rng(41);
    for (int it = 0; it < 400 && ok; it++) {
        int l = 1 + rng() % 400, r = l + rng() % 400;
        if (Solution().nonSpecialCount(l, r) != brute(l, r)) ok = false;
    }
    ok &= Solution().nonSpecialCount(1, 1000000000) == 1000000000 - 3401;   // pi(31622) = 3401
    cout << (ok ? "OK 3233" : "FAIL 3233") << "\n";
}
