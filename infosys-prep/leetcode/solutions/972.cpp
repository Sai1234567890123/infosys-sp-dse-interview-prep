// LC 972 Equal Rational Numbers
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // turn "I.N(R)" into an exact reduced fraction num/den
    pair<long long, long long> toFraction(const string& s) {
        string I = s, N = "", R = "";
        size_t dot = s.find('.');
        if (dot != string::npos) {
            I = s.substr(0, dot);
            string rest = s.substr(dot + 1);
            size_t par = rest.find('(');
            if (par == string::npos) N = rest;
            else { N = rest.substr(0, par); R = rest.substr(par + 1, rest.size() - par - 2); }
        }
        long long p10 = 1;
        for (size_t i = 0; i < N.size(); i++) p10 *= 10;              // 10^len(N)
        long long rep = 1;
        for (size_t i = 0; i < R.size(); i++) rep *= 10;
        rep -= 1;                                                      // 10^len(R) - 1 (like 99 for "(52)")
        long long iv = stoll(I), nv = N.empty() ? 0 : stoll(N), rv = R.empty() ? 0 : stoll(R);
        long long num, den;
        if (R.empty()) { den = p10; num = iv * den + nv; }
        else {
            // I + N/10^p + R/(10^p * (10^q - 1))
            den = p10 * rep;
            num = iv * den + nv * rep + rv;
        }
        long long g = __gcd(num, den);
        if (g == 0) g = 1;
        return {num / g, den / g};
    }
public:
    bool isRationalEqual(string s, string t) {
        return toFraction(s) == toFraction(t);                         // reduced fractions are unique
    }
};
// ---- tests ----
// brute: same parse, compare by cross-multiplying unreduced fractions in 128-bit
pair<__int128, __int128> raw(const string& s) {
    string I = s, N, R; size_t dot = s.find('.');
    if (dot != string::npos) { I = s.substr(0, dot); string r = s.substr(dot + 1); size_t p = r.find('(');
        if (p == string::npos) N = r; else { N = r.substr(0, p); R = r.substr(p + 1, r.size() - p - 2); } }
    // value = (I N R... ) using the formula  (INR - IN) / (10^p (10^q - 1))  or  IN / 10^p
    __int128 IN = stoll(I + N);
    __int128 p10 = 1; for (size_t i = 0; i < N.size(); i++) p10 *= 10;
    if (R.empty()) return {IN, p10};
    __int128 q10 = 1; for (size_t i = 0; i < R.size(); i++) q10 *= 10;
    __int128 INR = stoll(I + N + R);
    return {INR - IN, p10 * (q10 - 1)};
}
bool brute(const string& s, const string& t) { auto a = raw(s), b = raw(t); return a.first * b.second == b.first * a.second; }
mt19937 rng(972);
string digits(int len, int maxd) { string r; for (int i = 0; i < len; i++) r += char('0' + rng() % (maxd + 1)); return r; }
string randNum() {
    string I = to_string(rng() % 3); int form = rng() % 3;
    if (form == 0) return I;
    string N = digits(rng() % 3, 9);
    if (form == 1) return I + "." + N;
    string R = digits(1 + rng() % 2, 9); if (rng() % 3 == 0) R = string(R.size(), '9');
    return I + "." + N + "(" + R + ")";
}
string transform(const string& s) {          // an equal value written differently
    size_t par = s.find('(');
    if (par == string::npos) return s.find('.') == string::npos ? s + "." : s;
    string head = s.substr(0, par), R = s.substr(par + 1, s.size() - par - 2);
    if (rng() % 2) return head + R.substr(0, 1) + "(" + R.substr(1) + R.substr(0, 1) + ")";   // unroll one digit
    return head + "(" + R + R + ")";                                                         // double the period
}
int main() {
    bool ok = true;
    auto check = [&](string s, string t, bool exp, const char* name) {
        bool r = Solution().isRationalEqual(s, t); if (r != exp) { ok = false; cout << name << " got " << r << " for " << s << " " << t << "\n"; }
    };
    check("0.(52)", "0.5(25)", true, "ex1");
    check("0.1666(6)", "0.166(66)", true, "ex2");
    check("0.9(9)", "1.", true, "ex3");
    check("9999.9999(9999)", "10000", true, "big");
    for (int it = 0; it < 2000 && ok; it++) {
        string s = randNum(), t = rng() % 2 ? randNum() : transform(s);
        check(s, t, brute(s, t), "brute");
    }
    cout << (ok ? "OK 972" : "FAIL 972") << "\n";
}
