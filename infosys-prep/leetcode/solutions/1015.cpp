// LC 1015 Smallest Integer Divisible by K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int smallestRepunitDivByK(int k) {
        if (k % 2 == 0 || k % 5 == 0) return -1;   // 11...1 ends in 1: never a multiple of 2 or 5
        int r = 0;
        for (int len = 1; len <= k; len++) {       // only k possible remainders, so a cycle or 0 within k steps
            r = (r * 10 + 1) % k;                  // remainder of the repunit of length len
            if (r == 0) return len;
        }
        return -1;                                 // not reached when gcd(k, 10) = 1
    }
};
// ---- tests ----
int brute(int k) {
    // follow remainders until 0 or a repeat (no 2/5 shortcut)
    vector<bool> seen(k, false); int r = 1 % k;
    for (int len = 1;; len++) {
        if (r == 0) return len;
        if (seen[r]) return -1;
        seen[r] = true; r = (r * 10 + 1) % k;
    }
}
int main() {
    bool ok = true;
    ok &= Solution().smallestRepunitDivByK(1) == 1;
    ok &= Solution().smallestRepunitDivByK(2) == -1;
    ok &= Solution().smallestRepunitDivByK(3) == 3;
    for (int k = 1; k <= 3000 && ok; k++) if (Solution().smallestRepunitDivByK(k) != brute(k)) ok = false;
    ok &= Solution().smallestRepunitDivByK(99999) == brute(99999);
    cout << (ok ? "OK 1015" : "FAIL 1015") << "\n";
}
