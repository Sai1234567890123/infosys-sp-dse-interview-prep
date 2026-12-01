// LC 1342 Number of Steps to Reduce a Number to Zero
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfSteps(int num) {
        int steps = 0;
        while (num > 0) {
            if (num % 2 == 0) num /= 2;   // even: halve
            else num -= 1;                // odd: subtract one
            steps++;
        }
        return steps;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<pair<int,int>> ex = {{14,6},{8,4},{123,12},{0,0}};
    for (auto& [n, e] : ex) if (Solution().numberOfSteps(n) != e) { ok = false; printf("FAIL 1342 %d\n", n); }
    if (ok) printf("OK 1342\n");
}
