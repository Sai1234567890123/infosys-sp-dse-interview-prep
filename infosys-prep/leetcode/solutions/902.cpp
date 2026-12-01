// LC 902 Numbers At Most N Given Digit Set
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int atMostNGivenDigitSet(vector<string>& digits, int n) {
        string s = to_string(n);
        int L = s.size(), d = digits.size();
        vector<long long> pw(L + 1, 1);                            // pw[e] = d^e
        for (int e = 1; e <= L; e++) pw[e] = pw[e - 1] * d;
        long long ans = 0;
        for (int len = 1; len < L; len++) ans += pw[len];          // all shorter numbers
        for (int i = 0; i < L; i++) {                              // same length, walk n's digits
            bool same = false;
            for (auto& dg : digits) {
                if (dg[0] < s[i]) ans += pw[L - i - 1];  // smaller digit: rest is free
                else if (dg[0] == s[i]) same = true;
            }
            if (!same) return ans;                                 // cannot stay equal to n
        }
        return ans + 1;                                            // n itself is writable
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    vector<string> a = {"1","3","5","7"}, b = {"1","4","9"}, c = {"7"};
    ok &= s.atMostNGivenDigitSet(a, 100) == 20; ok &= s.atMostNGivenDigitSet(b, 1000000000) == 29523; ok &= s.atMostNGivenDigitSet(c, 8) == 1;
    mt19937 rng(22);
    for (int it = 0; it < 300; it++) {
        vector<string> dg; for (int x = 1; x <= 9; x++) if (rng() % 2) dg.push_back(string(1, '0' + x)); if (dg.empty()) dg.push_back("5");
        int n = rng() % 5000 + 1; int c2 = 0;
        for (int v = 1; v <= n; v++) { string t = to_string(v); bool g = true; for (char ch : t) { bool f = false; for (auto& q : dg) f |= q[0] == ch; g &= f; } c2 += g; }
        if (s.atMostNGivenDigitSet(dg, n) != c2) ok = false;
    }
    cout << (ok ? "OK 902" : "FAIL 902") << endl;
}
