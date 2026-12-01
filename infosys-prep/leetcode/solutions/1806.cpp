// LC 1806 Minimum Number of Operations to Reinitialize a Permutation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int reinitializePermutation(int n) {
        vector<int> perm(n), arr(n), start(n);
        iota(perm.begin(), perm.end(), 0);
        start = perm;
        int ops = 0;
        do {   // apply the operation exactly as described until we are back at the start
            for (int i = 0; i < n; i++)
                arr[i] = (i % 2 == 0) ? perm[i / 2] : perm[n / 2 + (i - 1) / 2];
            perm.swap(arr);
            ops++;
        } while (perm != start);
        return ops;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    if (s.reinitializePermutation(2) != 1) ok = false;
    if (s.reinitializePermutation(4) != 2) ok = false;
    if (s.reinitializePermutation(6) != 4) ok = false;
    // cross-check: answer is the multiplicative order of 2 modulo n-1 (and 1 for n = 2)
    for (int n = 2; n <= 1000 && ok; n += 2) {
        int e = 1;
        if (n > 2) { int x = 2 % (n - 1); e = 1; while (x != 1) { x = x * 2 % (n - 1); e++; } }
        if (s.reinitializePermutation(n) != e) { ok = false; printf("n=%d\n", n); }
    }
    puts(ok ? "OK 1806" : "FAIL 1806");
}
