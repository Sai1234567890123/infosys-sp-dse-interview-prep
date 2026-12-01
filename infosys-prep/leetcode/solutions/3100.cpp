// LC 3100 Water Bottles II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxBottlesDrunk(int numBottles, int numExchange) {
        int drunk = numBottles, empty = numBottles;   // drink everything first
        while (empty >= numExchange) {
            empty -= numExchange;                     // trade for one full bottle
            numExchange++;                            // the price goes up by one each trade
            drunk++; empty++;                         // drink it, gaining one empty
        }
        return drunk;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    ok &= sol.maxBottlesDrunk(13, 6) == 15;
    ok &= sol.maxBottlesDrunk(10, 3) == 13;
    puts(ok ? "OK 3100" : "FAIL 3100");
}
