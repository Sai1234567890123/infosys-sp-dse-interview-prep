// LC 1739 Building Boxes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumBoxes(int n) {
        // 1) largest full corner staircase: k layers hold 1+3+6+...+T(k) = k(k+1)(k+2)/6 boxes
        long long k = 0, total = 0;
        while (total + (k + 1) * (k + 2) / 2 <= n) { k++; total += k * (k + 1) / 2; }
        long long floor = k * (k + 1) / 2;          // its floor uses T(k) boxes
        // 2) the j-th extra floor box (along the next diagonal) lets j new boxes stand in total
        long long j = 0;
        while (total < n) { j++; total += j; }
        return (int)(floor + j);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().minimumBoxes(3) == 3;
    ok &= Solution().minimumBoxes(4) == 3;
    ok &= Solution().minimumBoxes(10) == 6;
    ok &= Solution().minimumBoxes(1) == 1;
    cout << (ok ? "OK 1739" : "FAIL 1739") << "\n";
}
