// LC 1131 Maximum of Absolute Value Expression
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxAbsValExpr(vector<int>& arr1, vector<int>& arr2) {
        int n = arr1.size(), best = 0;
        // |x| + |y| + |z| = max over signs of (sx*x + sy*y + sz*z). With z = i - j and both orders
        // of (i, j) allowed, sz = +1 is enough, leaving 4 sign choices for (sx, sy).
        int signs[4][2] = {{1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
        for (auto &s : signs) {
            int hi = INT_MIN, lo = INT_MAX;
            for (int i = 0; i < n; i++) {
                int v = s[0] * arr1[i] + s[1] * arr2[i] + i;   // value of the "i" part
                hi = max(hi, v); lo = min(lo, v);
            }
            best = max(best, hi - lo);                        // best pair for this sign choice
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& a, vector<int>& b) {
    int n = a.size(), best = 0;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) best = max(best, abs(a[i] - a[j]) + abs(b[i] - b[j]) + abs(i - j));
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, vector<int> b, int exp) { int r = Solution().maxAbsValExpr(a, b); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk({1,2,3,4}, {-1,4,5,6}, 13);
    chk({1,-2,-5,0,10}, {0,-2,-1,-7,-4}, 20);
    mt19937 rng(113);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 10; vector<int> a(n), b(n);
        for (int i = 0; i < n; i++) { a[i] = (int)(rng() % 21) - 10; b[i] = (int)(rng() % 21) - 10; }
        chk(a, b, brute(a, b));
    }
    cout << (ok ? "OK 1131" : "FAIL 1131") << "\n";
}
