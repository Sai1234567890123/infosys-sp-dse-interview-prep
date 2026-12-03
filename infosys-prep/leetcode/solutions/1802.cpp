// LC 1802 Maximum Value at a Given Index in a Bounded Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // minimal sum of `len` cells next to the peak, going down by 1 from v-1 and never below 1
    long long side(long long v, long long len) {
        if (len == 0) return 0;
        if (v - 1 >= len) return (v - 1 + v - len) * len / 2;   // v-1, v-2, ..., v-len
        return (v - 1) * v / 2 + (len - (v - 1));               // v-1 ... 1, then ones
    }
public:
    int maxValue(int n, int index, int maxSum) {
        long long lo = 1, hi = maxSum;
        while (lo < hi) {                                       // largest v with cost(v) <= maxSum
            long long mid = (lo + hi + 1) / 2;
            long long cost = mid + side(mid, index) + side(mid, n - 1 - index);
            if (cost <= maxSum) lo = mid; else hi = mid - 1;
        }
        return (int)lo;
    }
};
// ---- tests ----
int brute(int n, int idx, int ms) {
    int best = 1;
    for (int v = 1; v <= ms; v++) { long long s = 0; for (int i = 0; i < n; i++) s += max(1, v - abs(i - idx)); if (s <= ms) best = v; }
    return best;
}
int main() {
    bool ok = true;
    if (Solution().maxValue(4, 2, 6) != 2) { ok = false; cout << "FAIL 1802 ex1\n"; }
    if (Solution().maxValue(6, 1, 10) != 3) { ok = false; cout << "FAIL 1802 ex2\n"; }
    mt19937 rng(2);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 8 + 1, idx = rng() % n, ms = n + rng() % 40;
        if (Solution().maxValue(n, idx, ms) != brute(n, idx, ms)) { ok = false; cout << "FAIL 1802 brute\n"; }
    }
    if (Solution().maxValue(1000000000, 500000000, 1000000000) != 1) { ok = false; cout << "FAIL 1802 big\n"; }
    if (ok) cout << "OK 1802\n";
}
