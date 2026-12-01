// LC 2145 Count the Hidden Sequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfArrays(vector<int>& differences, int lower, int upper) {
        // fix hidden[0] = 0; track min and max of the prefix sums
        long long cur = 0, mn = 0, mx = 0;          // long long: sums reach 1e10
        for (int d : differences) {
            cur += d;
            mn = min(mn, cur);
            mx = max(mx, cur);
        }
        // shifting the whole sequence keeps the differences; span mx-mn must fit in [lower,upper]
        long long ways = (long long)(upper - lower) - (mx - mn) + 1;
        return (int)max(0LL, ways);
    }
};
// ---- tests ----
int brute(vector<int>& d, int lo, int hi) {
    int c = 0;
    for (int s = lo; s <= hi; s++) { long long v = s; bool g = true; for (int x : d) { v += x; if (v < lo || v > hi) { g = false; break; } } c += g; }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> d{1,-3,4}; ok &= Solution().numberOfArrays(d,1,6) == 2; }
    { vector<int> d{3,-4,5,1,-2}; ok &= Solution().numberOfArrays(d,-4,5) == 4; }
    { vector<int> d{4,-7,2}; ok &= Solution().numberOfArrays(d,3,6) == 0; }
    mt19937 rng(6);
    for (int t = 0; t < 300 && ok; t++) { int n = 1 + rng() % 6; vector<int> d(n); for (auto& x : d) x = (int)(rng() % 11) - 5; int lo = (int)(rng() % 11) - 5, hi = lo + rng() % 12; ok &= Solution().numberOfArrays(d,lo,hi) == brute(d,lo,hi); }
    puts(ok ? "OK 2145" : "FAIL 2145");
}
