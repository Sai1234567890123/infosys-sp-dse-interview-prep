// LC 2443 Sum of Number and Its Reverse
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int rev(int x) {
        int r = 0;
        while (x > 0) { r = r * 10 + x % 10; x /= 10; }   // leading zeros of the reverse just vanish
        return r;
    }
public:
    bool sumOfNumberAndReverse(int num) {
        // any valid x satisfies x <= num, and num <= 1e5, so try them all
        for (int x = 0; x <= num; x++)
            if (x + rev(x) == num) return true;
        return false;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().sumOfNumberAndReverse(443) == true;
    ok &= Solution().sumOfNumberAndReverse(63) == false;
    ok &= Solution().sumOfNumberAndReverse(181) == true;
    set<int> reach;   // brute: forward-generate every sum using string reversal
    for (int x = 0; x <= 3000; x++) { string s = to_string(x); reverse(s.begin(), s.end()); reach.insert(x + stoi(s)); }
    for (int num = 0; num <= 3000 && ok; num++) if (Solution().sumOfNumberAndReverse(num) != (bool)reach.count(num)) ok = false;
    cout << (ok ? "OK 2443" : "FAIL 2443") << "\n";
}
