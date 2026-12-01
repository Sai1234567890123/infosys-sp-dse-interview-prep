// LC 134 Gas Station
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        int total = 0, tank = 0, start = 0;
        for (int i = 0; i < (int)gas.size(); i++) {
            int diff = gas[i] - cost[i];
            total += diff;
            tank += diff;
            if (tank < 0) {        // cannot reach i+1 from start, nor from any station in between
                start = i + 1;
                tank = 0;
            }
        }
        return total >= 0 ? start : -1;   // enough gas overall => the last start works
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> g, vector<int> c, int exp) { int r = Solution().canCompleteCircuit(g, c); if (r != exp) { ok = false; printf("FAIL 134 got %d exp %d\n", r, exp); } };
    chk({1,2,3,4,5}, {3,4,5,1,2}, 3); chk({2,3,4}, {3,4,3}, -1);
    mt19937 rng(24);
    for (int t = 0; t < 400; t++) {   // brute: simulate every start (only cases with a unique answer)
        int n = rng() % 6 + 1; vector<int> g(n), c(n); for (int i = 0; i < n; i++) { g[i] = rng() % 5; c[i] = rng() % 5; }
        vector<int> good;
        for (int s = 0; s < n; s++) { int tank = 0; bool fine = true; for (int k = 0; k < n; k++) { int i = (s + k) % n; tank += g[i] - c[i]; if (tank < 0) fine = false; } if (fine) good.push_back(s); }
        if (good.size() <= 1) chk(g, c, good.empty() ? -1 : good[0]);
    }
    if (ok) puts("OK 134");
}
