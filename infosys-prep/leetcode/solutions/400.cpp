// LC 400 Nth Digit
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findNthDigit(int n) {
        long long len = 1, count = 9, start = 1;   // 9 one-digit numbers from 1, 90 two-digit from 10, ...
        long long k = n;
        while (k > len * count) {                  // skip whole blocks of equal-length numbers
            k -= len * count;
            len++; count *= 10; start *= 10;
        }
        long long num = start + (k - 1) / len;     // the number holding the digit
        string s = to_string(num);
        return s[(k - 1) % len] - '0';             // position inside that number
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().findNthDigit(3) == 3;
    ok &= Solution().findNthDigit(11) == 0;
    string seq; for (int x = 1; seq.size() < 300000; x++) seq += to_string(x);
    for (int n = 1; n <= 300000 && ok; n++)
        if (Solution().findNthDigit(n) != seq[n - 1] - '0') { ok = false; cout << "FAIL 400 " << n << "\n"; }
    ok &= Solution().findNthDigit(INT_MAX) == 2;
    cout << (ok ? "OK 400" : "FAIL 400") << "\n";
}
