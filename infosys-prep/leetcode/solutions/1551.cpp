// LC 1551 Minimum Operations to Make Array Equal
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(int n) {
        // target is the average n; the lower half needs (n-1) + (n-3) + ... ,
        // each operation moves one unit from the upper half to the lower half: total n*n/4
        return n * n / 4;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().minOperations(3) == 2;
    ok &= Solution().minOperations(6) == 9;
    for (int n = 1; n <= 10000 && ok; n++) {      // brute: sum of the deficits of the lower half
        long long want = 0;
        for (int i = 0; i < n; i++) if (2 * i + 1 < n) want += n - (2 * i + 1);
        if (Solution().minOperations(n) != want) ok = false;
    }
    cout << (ok ? "OK 1551" : "FAIL 1551") << "\n";
}
