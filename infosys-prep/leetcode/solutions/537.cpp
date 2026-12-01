// LC 537 Complex Number Multiplication
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string complexNumberMultiply(string num1, string num2) {
        auto parse = [](const string& s, int& re, int& im) {
            int plus = s.find('+');                  // the separator; signs follow it as "+-"
            re = stoi(s.substr(0, plus));
            im = stoi(s.substr(plus + 1, s.size() - plus - 2)); // drop the trailing 'i'
        };
        int a, b, c, d;
        parse(num1, a, b); parse(num2, c, d);
        // (a+bi)(c+di) = (ac - bd) + (ad + bc)i, since i^2 = -1
        return to_string(a * c - b * d) + "+" + to_string(a * d + b * c) + "i";
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    if (Solution().complexNumberMultiply("1+1i", "1+1i") != "0+2i") { ok = false; cout << "FAIL 537 ex1\n"; }
    if (Solution().complexNumberMultiply("1+-1i", "1+-1i") != "0+-2i") { ok = false; cout << "FAIL 537 ex2\n"; }
    mt19937 rng(12);
    for (int t = 0; t < 300; t++) {
        int a = int(rng() % 201) - 100, b = int(rng() % 201) - 100, c = int(rng() % 201) - 100, d = int(rng() % 201) - 100;
        string s1 = to_string(a) + "+" + to_string(b) + "i", s2 = to_string(c) + "+" + to_string(d) + "i";
        complex<long long> p = complex<long long>(a, b) * complex<long long>(c, d);
        string exp = to_string(p.real()) + "+" + to_string(p.imag()) + "i";
        if (Solution().complexNumberMultiply(s1, s2) != exp) { ok = false; cout << "FAIL 537 brute\n"; break; }
    }
    if (ok) cout << "OK 537\n";
}
