// LC 2827 Number of Beautiful Integers in the Range
#include <bits/stdc++.h>
using namespace std;
class Solution {
    string d;
    int k;
    int memo[11][21][21][2];   // pos, remainder, balance+10, started (only for not-tight states)
    bool seen[11][21][21][2];
    // count numbers by digit DP; diff = (#even - #odd) + 10
    int go(int pos, int rem, int diff, bool tight, bool started) {
        if (pos == (int)d.size()) return started && rem == 0 && diff == 10;
        if (!tight && seen[pos][rem][diff][started]) return memo[pos][rem][diff][started];
        int lim = tight ? d[pos] - '0' : 9, res = 0;
        for (int x = 0; x <= lim; x++) {
            bool ns = started || x != 0;          // leading zeros are not digits
            int nd = ns ? diff + (x % 2 == 0 ? 1 : -1) : diff;
            res += go(pos + 1, (rem * 10 + x) % k, nd, tight && x == lim, ns);
        }
        if (!tight) { seen[pos][rem][diff][started] = true; memo[pos][rem][diff][started] = res; }
        return res;
    }
    int countUpTo(int x) {   // beautiful numbers in [1, x]
        if (x <= 0) return 0;
        d = to_string(x);
        memset(seen, 0, sizeof seen);
        return go(0, 0, 10, true, false);
    }
public:
    int numberOfBeautifulIntegers(int low, int high, int k) {
        this->k = k;
        return countUpTo(high) - countUpTo(low - 1);
    }
};
// ---- tests ----
int brute(int lo, int hi, int k) {
    int c = 0;
    for (int x = lo; x <= hi; x++) {
        if (x % k) continue;
        int e = 0, o = 0, y = x;
        while (y) { (y % 10 % 2 ? o : e)++; y /= 10; }
        c += e == o;
    }
    return c;
}
int main() {
    bool ok = true;
    if (Solution().numberOfBeautifulIntegers(10, 20, 3) != 2) { ok = false; cout << "FAIL 2827 ex1\n"; }
    if (Solution().numberOfBeautifulIntegers(1, 10, 1) != 1) { ok = false; cout << "FAIL 2827 ex2\n"; }
    if (Solution().numberOfBeautifulIntegers(5, 5, 2) != 0) { ok = false; cout << "FAIL 2827 ex3\n"; }
    mt19937 rng(12);
    for (int t = 0; t < 300; t++) {
        int lo = rng() % 20000 + 1, hi = lo + rng() % 20000, k = rng() % 20 + 1;
        if (Solution().numberOfBeautifulIntegers(lo, hi, k) != brute(lo, hi, k)) { ok = false; cout << "FAIL 2827 brute\n"; break; }
    }
    if (ok) cout << "OK 2827\n";
}
