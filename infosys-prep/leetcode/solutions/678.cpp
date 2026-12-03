// LC 678 Valid Parenthesis String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool checkValidString(string s) {
        // [lo, hi] = range of possible counts of unmatched '(' after reading a prefix
        int lo = 0, hi = 0;
        for (char c : s) {
            if (c == '(') { lo++; hi++; }
            else if (c == ')') { lo--; hi--; }
            else { lo--; hi++; }          // '*' can be ')', '(' or empty
            if (hi < 0) return false;     // too many ')' even if every '*' is '('
            lo = max(lo, 0);              // a negative count is never a valid choice
        }
        return lo == 0;                   // some choice closes every '('
    }
};
// ---- tests ----
bool balanced(const string& t) { int b = 0; for (char c : t) { b += c == '(' ? 1 : -1; if (b < 0) return false; } return b == 0; }
bool brute(const string& s, int i = 0, string cur = "") {
    if (i == (int)s.size()) return balanced(cur);
    if (s[i] != '*') return brute(s, i + 1, cur + s[i]);
    return brute(s, i + 1, cur + '(') || brute(s, i + 1, cur + ')') || brute(s, i + 1, cur);
}
int main() {
    bool ok = true;
    ok &= Solution().checkValidString("()") == true;
    ok &= Solution().checkValidString("(*)") == true;
    ok &= Solution().checkValidString("(*))") == true;
    mt19937 rng(113);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; string s; for (int i = 0; i < n; i++) s += "()*"[rng() % 3];
        if (Solution().checkValidString(s) != brute(s)) { ok = false; cout << s << "\n"; }
    }
    cout << (ok ? "OK 678" : "FAIL 678") << "\n";
}
