// LC 1012 Numbers With Repeated Digits
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    // permutations: P(a, b) = a * (a-1) * ... (b terms)
    int perm(int a, int b) { int r = 1; for (int i = 0; i < b; i++) r *= a - i; return r; }
    int numDupDigitsAtMostN(int n) {
        // Count numbers in [1, n] with all distinct digits, then subtract from n.
        string s = to_string(n + 1);          // count distinct-digit numbers < n+1
        int L = s.size(), uniq = 0;
        for (int len = 1; len < L; len++) uniq += 9 * perm(9, len - 1); // shorter numbers
        int used = 0;                         // bitmask of digits in the matched prefix
        for (int i = 0; i < L; i++) {
            int d = s[i] - '0';
            for (int x = (i == 0 ? 1 : 0); x < d; x++)   // put a smaller digit here, rest free
                if (!(used >> x & 1)) uniq += perm(9 - i, L - i - 1);
            if (used >> d & 1) break;         // prefix itself repeats: nothing more to count
            used |= 1 << d;
        }
        return n - uniq;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    if (Solution().numDupDigitsAtMostN(20) != 1) { ok = false; cout << "FAIL 1012 ex1\n"; }
    if (Solution().numDupDigitsAtMostN(100) != 10) { ok = false; cout << "FAIL 1012 ex2\n"; }
    if (Solution().numDupDigitsAtMostN(1000) != 262) { ok = false; cout << "FAIL 1012 ex3\n"; }
    int dup = 0;                              // brute: running count for every n up to 200000
    for (int x = 1; x <= 200000 && ok; x++) {
        int seen = 0, y = x; bool rep = false; while (y) { int d = y % 10; if (seen >> d & 1) rep = true; seen |= 1 << d; y /= 10; }
        dup += rep;
        if (x % 97 == 0 || x < 2000) if (Solution().numDupDigitsAtMostN(x) != dup) { ok = false; cout << "FAIL 1012 brute " << x << "\n"; }
    }
    if (Solution().numDupDigitsAtMostN(1000000000) <= 0) { ok = false; cout << "FAIL 1012 big\n"; }
    if (ok) cout << "OK 1012\n";
}
