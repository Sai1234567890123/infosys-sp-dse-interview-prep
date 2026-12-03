// LC 592 Fraction Addition and Subtraction
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string fractionAddition(string expression) {
        long long num = 0, den = 1;          // running sum num/den
        int i = 0, n = expression.size();
        while (i < n) {
            int sign = 1;
            if (expression[i] == '+' || expression[i] == '-') { if (expression[i] == '-') sign = -1; i++; }
            long long a = 0, b = 0;
            while (isdigit(expression[i])) a = a * 10 + (expression[i++] - '0');
            i++;                              // skip '/'
            while (i < n && isdigit(expression[i])) b = b * 10 + (expression[i++] - '0');
            num = num * b + sign * a * den;   // num/den + sign*a/b
            den *= b;
            long long g = gcd(llabs(num), den); // reduce every step to keep numbers small
            num /= g; den /= g;
        }
        return to_string(num) + "/" + to_string(den);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    if (Solution().fractionAddition("-1/2+1/2") != "0/1") { ok = false; cout << "FAIL 592 ex1\n"; }
    if (Solution().fractionAddition("-1/2+1/2+1/3") != "1/3") { ok = false; cout << "FAIL 592 ex2\n"; }
    if (Solution().fractionAddition("1/3-1/2") != "-1/6") { ok = false; cout << "FAIL 592 ex3\n"; }
    mt19937 rng(13);
    for (int t = 0; t < 400; t++) {      // brute: everything over common denominator 2520 = lcm(1..10)
        int k = rng() % 10 + 1; string e; long long tot = 0;
        for (int j = 0; j < k; j++) {
            int a, b; do { a = rng() % 10 + 1; b = rng() % 10 + 1; } while (gcd(a, b) != 1);
            bool neg = rng() % 2; if (neg) e += "-"; else if (j) e += "+";
            e += to_string(a) + "/" + to_string(b); tot += (neg ? -1 : 1) * 2520LL / b * a;
        }
        long long g = gcd(llabs(tot), 2520LL); string exp = to_string(tot / g) + "/" + to_string(2520 / g);
        if (Solution().fractionAddition(e) != exp) { ok = false; cout << "FAIL 592 brute " << e << "\n"; break; }
    }
    if (ok) cout << "OK 592\n";
}
