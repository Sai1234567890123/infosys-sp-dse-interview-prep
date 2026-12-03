// LC 166 Fraction to Recurring Decimal
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string fractionToDecimal(int numerator, int denominator) {
        if (numerator == 0) return "0";
        string out;
        if ((numerator < 0) ^ (denominator < 0)) out += '-';
        long long num = llabs((long long)numerator), den = llabs((long long)denominator);   // avoid INT_MIN overflow
        out += to_string(num / den);
        long long rem = num % den;
        if (rem == 0) return out;
        out += '.';
        unordered_map<long long, int> pos;     // remainder -> index in out where its digit was written
        while (rem != 0) {
            auto it = pos.find(rem);
            if (it != pos.end()) {             // same remainder again: digits repeat from that point
                out.insert(it->second, "(");
                out += ')';
                break;
            }
            pos[rem] = out.size();
            rem *= 10;                         // long division step
            out += char('0' + rem / den);
            rem %= den;
        }
        return out;
    }
};
// ---- tests ----
typedef __int128 i128;
// parse "[-]I[.F[(R)]]" back into a fraction P/Q and check P*den == num*Q
bool checkValue(const string &s, long long num, long long den) {
    size_t p = 0; bool neg = false;
    if (s[p] == '-') { neg = true; p++; }
    i128 I = 0; while (p < s.size() && isdigit(s[p])) I = I * 10 + (s[p++] - '0');
    string F, R;
    if (p < s.size() && s[p] == '.') {
        p++;
        while (p < s.size() && isdigit(s[p])) F += s[p++];
        if (p < s.size() && s[p] == '(') { p++; while (s[p] != ')') R += s[p++]; p++; if (R.empty()) return false; }
    }
    if (p != s.size()) return false;
    i128 tf = 1; for (size_t i = 0; i < F.size(); i++) tf *= 10;
    i128 tr = 1; for (size_t i = 0; i < R.size(); i++) tr *= 10;
    i128 f = 0; for (char c : F) f = f * 10 + (c - '0');
    i128 r = 0; for (char c : R) r = r * 10 + (c - '0');
    // value = I + f/tf + r/(tf*(tr-1))   (if no R: tr-1 = 0, use r = 0 and denominator tf)
    i128 Q, P;
    if (R.empty()) { Q = tf; P = I * tf + f; }
    else { Q = tf * (tr - 1); P = I * Q + f * (tr - 1) + r; }
    if (neg) P = -P;
    return P * (i128)den == (i128)num * Q;
}
int main() {
    bool ok = true;
    ok &= Solution().fractionToDecimal(1, 2) == "0.5";
    ok &= Solution().fractionToDecimal(2, 1) == "2";
    ok &= Solution().fractionToDecimal(4, 333) == "0.(012)";
    ok &= Solution().fractionToDecimal(-2147483648, -1) == "2147483648";
    ok &= Solution().fractionToDecimal(-50, 8) == "-6.25";
    ok &= Solution().fractionToDecimal(1, -2147483648) == "-0.0000000004656612873077392578125";
    ok &= Solution().fractionToDecimal(0, -5) == "0";
    ok &= Solution().fractionToDecimal(1, 6) == "0.1(6)";
    mt19937 rng(166);
    for (int it = 0; it < 2000 && ok; it++) {
        long long num = (long long)(rng() % 2001) - 1000, den = 0;
        while (den == 0) den = (long long)(rng() % 41) - 20;
        string s = Solution().fractionToDecimal((int)num, (int)den);
        if (!checkValue(s, num, den)) { ok = false; cout << "FAIL 166 brute " << num << "/" << den << " -> " << s << "\n"; }
    }
    cout << (ok ? "OK 166" : "FAIL 166") << "\n";
}
