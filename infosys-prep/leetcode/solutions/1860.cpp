// LC 1860 Incremental Memory Leak
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> memLeak(int memory1, int memory2) {
        int i = 1;
        // i only grows to about sqrt(2 * 2^31) ~ 65,000, so plain simulation is fast
        while (max(memory1, memory2) >= i) {
            if (memory1 >= memory2) memory1 -= i;   // ties go to stick 1
            else memory2 -= i;
            i++;
        }
        return {i, memory1, memory2};
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    ok &= sol.memLeak(2, 2) == vector<int>({3,1,0});
    ok &= sol.memLeak(8, 11) == vector<int>({6,0,4});
    vector<int> big = sol.memLeak(INT_MAX, INT_MAX);
    ok &= big[1] >= 0 && big[2] >= 0 && big[1] < big[0] && big[2] < big[0];
    puts(ok ? "OK 1860" : "FAIL 1860");
}
