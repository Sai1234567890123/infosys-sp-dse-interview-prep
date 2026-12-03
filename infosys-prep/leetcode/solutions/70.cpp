// LC 70 Climbing Stairs
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int climbStairs(int n) {
        // ways(i) = ways(i-1) + ways(i-2): last move was 1 step or 2 steps
        int a = 1, b = 1;          // ways(0), ways(1)
        for (int i = 2; i <= n; i++) { int c = a + b; a = b; b = c; }
        return b;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    if (Solution().climbStairs(2) != 2) { ok = false; printf("FAIL 70 n=2\n"); }
    if (Solution().climbStairs(3) != 3) { ok = false; printf("FAIL 70 n=3\n"); }
    if (Solution().climbStairs(45) != 1836311903) { ok = false; printf("FAIL 70 n=45\n"); }
    if (ok) printf("OK 70\n");
}
