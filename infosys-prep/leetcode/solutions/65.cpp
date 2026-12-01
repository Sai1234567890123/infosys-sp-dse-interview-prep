// LC 65 Valid Number
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isNumber(string s) {
        bool digit = false, dot = false, exp = false;
        for (size_t i = 0; i < s.size(); i++) {
            char c = s[i];
            if (isdigit(c)) digit = true;
            else if (c == '+' || c == '-') {
                // a sign may only be first, or right after the exponent letter
                if (i > 0 && s[i - 1] != 'e' && s[i - 1] != 'E') return false;
            } else if (c == 'e' || c == 'E') {
                if (exp || !digit) return false;   // one exponent, and it needs a number before it
                exp = true;
                digit = false;                     // the exponent needs its own digits
            } else if (c == '.') {
                if (dot || exp) return false;      // one dot, never inside the exponent
                dot = true;
            } else return false;                   // any other character
        }
        return digit;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    if (Solution().isNumber("0") != true) { ok = false; cout << "FAIL 65 ex1\n"; }
    if (Solution().isNumber("e") != false) { ok = false; cout << "FAIL 65 ex2\n"; }
    if (Solution().isNumber(".") != false) { ok = false; cout << "FAIL 65 ex3\n"; }
    // the valid / invalid lists from the statement
    for (string v : {"2","0089","-0.1","+3.14","4.","-.9","2e10","-90E3","3e+7","+6e-1","53.5e93","-123.456e789"})
        if (!Solution().isNumber(v)) { ok = false; cout << "FAIL 65 valid " << v << "\n"; }
    for (string v : {"abc","1a","1e","e3","99e2.5","--6","-+3","95a54e53",".e1","+","1e+","+.","4e-.5"})
        if (Solution().isNumber(v)) { ok = false; cout << "FAIL 65 invalid " << v << "\n"; }
    if (ok) cout << "OK 65\n";
}
