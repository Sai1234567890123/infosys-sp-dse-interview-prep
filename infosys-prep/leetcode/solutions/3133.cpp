// LC 3133 Minimum Array End
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minEnd(int n, int x) {
        // Every element must contain all bits of x. The free (zero) bits of x act as a counter:
        // the k-th valid number is x with the bits of k written into x's zero positions.
        long long res = x, k = n - 1;
        for (long long bit = 1; k > 0; bit <<= 1) {
            if (!(res & bit)) {               // a free position
                if (k & 1) res |= bit;
                k >>= 1;
            }
        }
        return res;
    }
};
// ---- tests ----
long long brute(int n, int x) {
    long long v = x;
    for (int i = 1; i < n; i++) { v++; while ((v & x) != x) v++; }
    return v;
}
int main() {
    bool ok = true;
    if (Solution().minEnd(3, 4) != 6) { ok = false; cout << "FAIL 3133 ex1\n"; }
    if (Solution().minEnd(2, 7) != 15) { ok = false; cout << "FAIL 3133 ex2\n"; }
    mt19937 rng(5);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 50 + 1, x = rng() % 300 + 1;
        if (Solution().minEnd(n, x) != brute(n, x)) { ok = false; cout << "FAIL 3133 brute\n"; break; }
    }
    if (Solution().minEnd(100000000, 100000000) <= 0) { ok = false; cout << "FAIL 3133 big\n"; }
    if (ok) cout << "OK 3133\n";
}
