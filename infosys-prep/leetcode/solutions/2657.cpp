// LC 2657 Find the Prefix Common Array of Two Arrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findThePrefixCommonArray(vector<int>& A, vector<int>& B) {
        int n = A.size(), common = 0;
        vector<int> cnt(n + 1, 0), C(n);
        for (int i = 0; i < n; i++) {
            if (++cnt[A[i]] == 2) common++;            // value now seen in both prefixes
            if (++cnt[B[i]] == 2) common++;            // (each value appears once per permutation)
            C[i] = common;
        }
        return C;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{1,3,2,4}, b{3,1,2,4}; ok &= Solution().findThePrefixCommonArray(a, b) == vector<int>({0,2,3,4}); }
    { vector<int> a{2,3,1}, b{3,1,2}; ok &= Solution().findThePrefixCommonArray(a, b) == vector<int>({0,1,3}); }
    mt19937 rng(89);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n), b(n); iota(a.begin(), a.end(), 1); iota(b.begin(), b.end(), 1);
        shuffle(a.begin(), a.end(), rng); shuffle(b.begin(), b.end(), rng);
        vector<int> exp;
        for (int i = 0; i < n; i++) { int c = 0; for (int x = 0; x <= i; x++) for (int y = 0; y <= i; y++) c += a[x] == b[y]; exp.push_back(c); }
        if (Solution().findThePrefixCommonArray(a, b) != exp) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2657" : "FAIL 2657") << "\n";
}
