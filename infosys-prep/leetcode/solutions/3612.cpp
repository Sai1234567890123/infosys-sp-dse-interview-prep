// LC 3612 Process String with Special Operations I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string processStr(string s) {
        string res;
        for (char ch : s) {
            if (ch == '*') { if (!res.empty()) res.pop_back(); }   // delete last character
            else if (ch == '#') res += res;                        // duplicate and append
            else if (ch == '%') reverse(res.begin(), res.end());   // reverse
            else res += ch;                                        // letter: append
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().processStr("a#b%*") == "ba";
    ok &= Solution().processStr("z*#") == "";
    cout << (ok ? "OK 3612" : "FAIL 3612") << "\n";
}
