// LC 2240 Number of Ways to Buy Pens and Pencils
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long waysToBuyPensPencils(int total, int cost1, int cost2) {
        long long ways = 0;
        // fix the number of pens; the leftover money allows 0..left/cost2 pencils
        for (long long pens = 0; pens * cost1 <= total; pens++) {
            long long left = total - pens * cost1;
            ways += left / cost2 + 1;
        }
        return ways;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().waysToBuyPensPencils(20, 10, 5) == 9;
    ok &= Solution().waysToBuyPensPencils(5, 10, 10) == 1;
    mt19937 rng(79);
    for (int it = 0; it < 400 && ok; it++) {
        int t = 1 + rng() % 60, c1 = 1 + rng() % 15, c2 = 1 + rng() % 15; long long want = 0;
        for (int i = 0; i * c1 <= t; i++) for (int j = 0; i * c1 + j * c2 <= t; j++) want++;
        if (Solution().waysToBuyPensPencils(t, c1, c2) != want) ok = false;
    }
    ok &= Solution().waysToBuyPensPencils(1000000, 1, 1) == 500001500001LL;
    cout << (ok ? "OK 2240" : "FAIL 2240") << "\n";
}
