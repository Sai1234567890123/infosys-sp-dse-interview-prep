// LC 12 Integer to Roman
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string intToRoman(int num) {
        // values in decreasing order, including the six subtractive forms (CM, CD, XC, XL, IX, IV)
        static const int val[] = {1000, 900, 500, 400, 100, 90, 50, 40, 10, 9, 5, 4, 1};
        static const char* sym[] = {"M", "CM", "D", "CD", "C", "XC", "L", "XL", "X", "IX", "V", "IV", "I"};
        string out;
        for (int i = 0; i < 13; i++)
            while (num >= val[i]) { out += sym[i]; num -= val[i]; }   // greedily use the largest symbol that fits
        return out;
    }
};
// ---- tests ----
string brute(int n) {   // digit-by-digit lookup tables
    static const string th[] = {"", "M", "MM", "MMM"};
    static const string hu[] = {"", "C", "CC", "CCC", "CD", "D", "DC", "DCC", "DCCC", "CM"};
    static const string te[] = {"", "X", "XX", "XXX", "XL", "L", "LX", "LXX", "LXXX", "XC"};
    static const string on[] = {"", "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX"};
    return th[n / 1000] + hu[n / 100 % 10] + te[n / 10 % 10] + on[n % 10];
}
int main() {
    bool ok = true;
    ok &= Solution().intToRoman(3749) == "MMMDCCXLIX";
    ok &= Solution().intToRoman(58) == "LVIII";
    ok &= Solution().intToRoman(1994) == "MCMXCIV";
    for (int n = 1; n <= 3999 && ok; n++)   // exhaustive check of the whole input range
        if (Solution().intToRoman(n) != brute(n)) { ok = false; cout << "FAIL 12 brute " << n << "\n"; }
    cout << (ok ? "OK 12" : "FAIL 12") << "\n";
}
