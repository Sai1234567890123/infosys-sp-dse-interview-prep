// LC 458 Poor Pigs
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int poorPigs(int buckets, int minutesToDie, int minutesToTest) {
        int states = minutesToTest / minutesToDie + 1;   // a pig dies in round 1, 2, ..., or survives
        int pigs = 0;
        long long cover = 1;                             // buckets distinguishable with `pigs` pigs
        while (cover < buckets) { cover *= states; pigs++; }
        return pigs;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    ok &= sol.poorPigs(4, 15, 15) == 2;
    ok &= sol.poorPigs(4, 15, 30) == 2;
    ok &= sol.poorPigs(1, 1, 1) == 0;
    ok &= sol.poorPigs(1000, 15, 60) == 5;
    puts(ok ? "OK 458" : "FAIL 458");
}
