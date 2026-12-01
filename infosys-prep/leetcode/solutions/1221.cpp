// LC 1221 Split a String in Balanced Strings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int balancedStringSplit(string s) {
        int bal = 0, pieces = 0;
        for (char c : s) {
            bal += (c == 'L') ? 1 : -1;
            if (bal == 0) pieces++;   // cut as soon as the prefix is balanced
        }
        return pieces;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().balancedStringSplit("RLRRLLRLRL") == 4;
    ok &= Solution().balancedStringSplit("RLRRRLLRLL") == 2;
    ok &= Solution().balancedStringSplit("LLLLRRRR") == 1;
    cout << (ok ? "OK 1221" : "FAIL 1221") << "\n";
}
