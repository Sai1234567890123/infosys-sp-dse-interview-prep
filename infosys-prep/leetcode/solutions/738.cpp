// LC 738 Monotone Increasing Digits
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int monotoneIncreasingDigits(int n) {
        string s = to_string(n);
        int mark = s.size();                 // from here on, digits become '9'
        for (int i = (int)s.size() - 1; i > 0; i--) {
            if (s[i - 1] > s[i]) {           // drop found: lower the left digit
                s[i - 1]--;
                mark = i;
            }
        }
        for (int i = mark; i < (int)s.size(); i++) s[i] = '9';
        return stoi(s);
    }
};
// ---- tests ----
bool mono(int x) { string s = to_string(x); return is_sorted(s.begin(), s.end()); }
int main() {
    Solution sol; bool ok = true;
    ok &= sol.monotoneIncreasingDigits(10) == 9;
    ok &= sol.monotoneIncreasingDigits(1234) == 1234;
    ok &= sol.monotoneIncreasingDigits(332) == 299;
    for (int n = 0; n <= 20000 && ok; n++) {
        int b = n; while (!mono(b)) b--;
        if (sol.monotoneIncreasingDigits(n) != b) { ok = false; printf("FAIL 738 n=%d\n", n); }
    }
    ok &= sol.monotoneIncreasingDigits(1000000000) == 999999999;
    puts(ok ? "OK 738" : "FAIL 738");
}
