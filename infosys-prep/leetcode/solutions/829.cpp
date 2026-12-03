// LC 829 Consecutive Numbers Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int consecutiveNumbersSum(int n) {
        // n = a + (a+1) + ... + (a+k-1) = k*a + k(k-1)/2 with a >= 1
        int ways = 0;
        for (long long k = 1; k * (k + 1) / 2 <= n; k++) {   // smallest sum of k terms is 1+..+k
            long long rest = n - k * (k - 1) / 2;               // must equal k*a
            if (rest % k == 0) ways++;                          // a = rest/k is a positive integer
        }
        return ways;
    }
};
// ---- tests ----
int brute(int n) {
    int c = 0;
    for (int a = 1; a <= n; a++) { int s = 0; for (int b = a; s < n; b++) s += b; if (s == n) c++; }
    return c;
}
int main() {
    bool ok = true;
    ok &= Solution().consecutiveNumbersSum(5) == 2;
    ok &= Solution().consecutiveNumbersSum(9) == 3;
    ok &= Solution().consecutiveNumbersSum(15) == 4;
    for (int n = 1; n <= 1500 && ok; n++)
        if (Solution().consecutiveNumbersSum(n) != brute(n)) { ok = false; cout << "FAIL 829 " << n << "\n"; }
    ok &= Solution().consecutiveNumbersSum(1000000000) > 0;
    cout << (ok ? "OK 829" : "FAIL 829") << "\n";
}
