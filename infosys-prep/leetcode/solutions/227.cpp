// LC 227 Basic Calculator II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int calculate(string s) {
        long long result = 0, last = 0, num = 0;   // last = the current term (+/- sign included)
        char op = '+';                              // operator before num
        for (int i = 0; i <= (int)s.size(); i++) {
            char c = i < (int)s.size() ? s[i] : '+';   // sentinel flushes the final number
            if (isdigit(c)) { num = num * 10 + (c - '0'); continue; }
            if (c == ' ') continue;
            if (op == '+') { result += last; last = num; }        // finished term goes into result
            else if (op == '-') { result += last; last = -num; }
            else if (op == '*') last = last * num;                // * and / bind to the current term
            else last = last / num;                                // C++ division truncates toward zero
            op = c; num = 0;
        }
        return (int)(result + last);
    }
};
// ---- tests ----
// brute: recursive descent parser
struct P { string s; size_t i = 0;
    void sp() { while (i < s.size() && s[i] == ' ') i++; }
    long long num() { sp(); long long v = 0; while (i < s.size() && isdigit(s[i])) v = v * 10 + (s[i++] - '0'); return v; }
    long long term() { long long v = num(); sp(); while (i < s.size() && (s[i] == '*' || s[i] == '/')) { char o = s[i++]; long long w = num(); v = o == '*' ? v * w : v / w; sp(); } return v; }
    long long expr() { long long v = term(); sp(); while (i < s.size() && (s[i] == '+' || s[i] == '-')) { char o = s[i++]; long long w = term(); v = o == '+' ? v + w : v - w; sp(); } return v; } };
int main() {
    bool ok = true;
    ok &= Solution().calculate("3+2*2") == 7;
    ok &= Solution().calculate(" 3/2 ") == 1;
    ok &= Solution().calculate(" 3+5 / 2 ") == 5;
    if (!ok) { cout << "FAIL 227 examples\n"; return 0; }
    mt19937 rng(37);
    for (int it = 0; it < 500; it++) {
        int k = rng() % 7; string e = string(rng() % 2, ' ') + to_string(rng() % 50);
        for (int i = 0; i < k; i++) { char o = "+-*/"[rng() % 4]; e += string(rng() % 2, ' '); e += o; e += string(rng() % 2, ' ');
            e += to_string(o == '/' ? 1 + rng() % 9 : rng() % 50); }
        P p; p.s = e;
        if (Solution().calculate(e) != p.expr()) { cout << "FAIL 227 brute " << e << "\n"; return 0; }
    }
    cout << "OK 227\n";
}
