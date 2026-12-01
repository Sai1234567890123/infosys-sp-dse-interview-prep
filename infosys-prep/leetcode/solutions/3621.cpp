// LC 3621 Number of Integers With Popcount-Depth Equal to K I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long popcountDepth(long long n, int k) {
        if (k == 0) return 1;                          // only x = 1 has depth 0
        // depth of small numbers (popcount of x <= 50)
        vector<int> depth(65, 0);
        for (int c = 2; c < 65; c++) depth[c] = depth[__builtin_popcount(c)] + 1;
        // C[i][j] binomials for counting numbers <= n with exactly c set bits
        long long C[64][64] = {};
        for (int i = 0; i < 64; i++) { C[i][0] = 1; for (int j = 1; j <= i; j++) C[i][j] = C[i - 1][j - 1] + C[i - 1][j]; }
        auto countBits = [&](int c) {                  // #x in [1, n] with popcount(x) == c
            long long cnt = 0; int seen = 0;
            for (int b = 62; b >= 0; b--) {
                if (!(n >> b & 1)) continue;
                // put 0 at bit b (n has 1): the lower b bits are free
                if (c - seen >= 0 && c - seen <= b) cnt += C[b][c - seen];
                seen++;
            }
            if (seen == c) cnt++;                      // x = n itself
            return cnt;
        };
        long long ans = 0;
        for (int c = 1; c <= 60; c++)
            if (depth[c] == k - 1) ans += countBits(c);  // depth(x) = 1 + depth(popcount(x)) for x > 1
        if (k == 1) ans--;                             // x = 1 has popcount 1 but depth 0, not 1
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    ok &= s.popcountDepth(4, 1) == 2; ok &= s.popcountDepth(7, 2) == 3;
    auto dep = [](long long x) { int d = 0; while (x != 1) { x = __builtin_popcountll(x); d++; } return d; };
    mt19937 rng(10);
    for (int it = 0; it < 300; it++) {
        long long n = rng() % 3000 + 1; int k = rng() % 6;
        long long b = 0; for (long long x = 1; x <= n; x++) b += dep(x) == k;
        if (s.popcountDepth(n, k) != b) ok = false;
    }
    cout << (ok ? "OK 3621" : "FAIL 3621") << endl;
}
