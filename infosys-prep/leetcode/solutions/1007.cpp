// LC 1007 Minimum Domino Rotations For Equal Row
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // rotations to make the top row or the bottom row all equal to x, or -1
    int tryValue(vector<int>& tops, vector<int>& bottoms, int x) {
        int rotTop = 0, rotBottom = 0;
        for (size_t i = 0; i < tops.size(); i++) {
            if (tops[i] != x && bottoms[i] != x) return -1;   // x missing on this domino
            if (tops[i] != x) rotTop++;                       // rotate to bring x to the top
            if (bottoms[i] != x) rotBottom++;                 // rotate to bring x to the bottom
        }
        return min(rotTop, rotBottom);
    }
public:
    int minDominoRotations(vector<int>& tops, vector<int>& bottoms) {
        // the common value must appear on domino 0, so only two candidates
        int a = tryValue(tops, bottoms, tops[0]);
        if (a != -1) return a;
        return tryValue(tops, bottoms, bottoms[0]);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, vector<int> b, int exp) { int r = Solution().minDominoRotations(a, b); if (r != exp) { ok = false; printf("FAIL 1007 got %d exp %d\n", r, exp); } };
    chk({2,1,2,4,2,2}, {5,2,6,2,3,2}, 2); chk({3,5,1,2,3}, {3,6,3,3,4}, -1);
    mt19937 rng(15);
    for (int t = 0; t < 400; t++) {   // brute: try all rotation subsets
        int n = rng() % 6 + 2; vector<int> a(n), b(n); for (int i = 0; i < n; i++) { a[i] = rng() % 3 + 1; b[i] = rng() % 3 + 1; }
        int best = INT_MAX;
        for (int m = 0; m < (1 << n); m++) { vector<int> x = a, y = b; for (int i = 0; i < n; i++) if (m >> i & 1) swap(x[i], y[i]);
            if (count(x.begin(), x.end(), x[0]) == n || count(y.begin(), y.end(), y[0]) == n) best = min(best, __builtin_popcount(m)); }
        chk(a, b, best == INT_MAX ? -1 : best);
    }
    if (ok) puts("OK 1007");
}
