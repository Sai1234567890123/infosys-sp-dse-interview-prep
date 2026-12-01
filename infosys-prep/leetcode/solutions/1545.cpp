// LC 1545 Find Kth Bit in Nth Binary String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    char findKthBit(int n, int k) {
        // S_n = S_{n-1} + "1" + reverse(invert(S_{n-1})), length 2^n - 1
        bool flip = false;
        while (n > 1) {
            int mid = 1 << (n - 1);               // position of the middle '1'
            if (k == mid) return flip ? '0' : '1';
            if (k > mid) { k = 2 * mid - k; flip = !flip; }   // mirror into the left half, bit is inverted
            n--;
        }
        return flip ? '1' : '0';                  // S_1 = "0"
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    ok &= sol.findKthBit(3, 1) == '0';
    ok &= sol.findKthBit(4, 11) == '1';
    string s = "0";
    for (int n = 1; n <= 10; n++) {
        if (n > 1) { string r = s; reverse(r.begin(), r.end()); for (char& c : r) c ^= 1; s = s + "1" + r; }
        for (int k = 1; k <= (int)s.size(); k++) if (sol.findKthBit(n, k) != s[k - 1]) ok = false;
    }
    puts(ok ? "OK 1545" : "FAIL 1545");
}
