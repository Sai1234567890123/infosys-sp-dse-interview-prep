// LC 1404 Number of Steps to Reduce a Number in Binary Representation to One
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numSteps(string s) {
        int steps = 0, carry = 0;
        // walk from the lowest bit up to (but not including) the leading 1
        for (int i = (int)s.size() - 1; i > 0; i--) {
            int bit = (s[i] - '0') + carry;
            if (bit == 1) { steps += 2; carry = 1; }   // odd: +1 (makes carry) then /2
            else steps += 1;                           // even (0, or 1+carry=2): just /2, carry stays
        }
        return steps + carry;   // a final carry turns the leading 1 into "10": one more division
    }
};
// ---- tests ----
int brute(string s) {   // small numbers only
    unsigned long long v = stoull(s, nullptr, 2); int st = 0;
    while (v != 1) { v = (v & 1) ? v + 1 : v / 2; st++; }
    return st;
}
int main() {
    bool ok = true;
    vector<pair<string,int>> tc = {{"1101",6},{"10",1},{"1",0}};
    for (auto& [s, e] : tc) if (Solution().numSteps(s) != e) { ok = false; cout << "FAIL 1404 " << s << "\n"; }
    mt19937 rng(9);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 30 + 1; string s = "1"; for (int i = 1; i < n; i++) s += char('0' + rng() % 2);
        if (Solution().numSteps(s) != brute(s)) { ok = false; cout << "FAIL 1404 brute " << s << "\n"; break; }
    }
    if (ok) cout << "OK 1404\n";
}
