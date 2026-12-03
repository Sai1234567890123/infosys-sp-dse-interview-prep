// LC 3463 Check If Digits Are Equal in String After Operations II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // C(n, r) mod p for small prime p via Lucas: product of C(n_i, r_i) over base-p digits
    int lucas(int n, int r, int p) {
        static const int c[5][5] = {{1,0,0,0,0},{1,1,0,0,0},{1,2,1,0,0},{1,3,3,1,0},{1,4,6,4,1}};   // small Pascal rows
        int res = 1;
        while (n || r) {
            int a = n % p, b = r % p;
            if (b > a) return 0;
            res = res * (c[a][b] % p) % p;
            n /= p; r /= p;
        }
        return res;
    }
    int binom10(int n, int r) {                     // CRT: combine residues mod 2 and mod 5 into mod 10
        int m2 = lucas(n, r, 2), m5 = lucas(n, r, 5);
        for (int x = m5; ; x += 5) if (x % 2 == m2) return x;   // x in {m5, m5+5}
    }
public:
    bool hasSameDigits(string s) {
        int n = s.size(), m = n - 2;
        // after the reductions, first digit = sum C(m,i)*s[i], second = sum C(m,i)*s[i+1]  (mod 10)
        int d1 = 0, d2 = 0;
        for (int i = 0; i <= m; i++) {
            int c = binom10(m, i);
            d1 = (d1 + c * (s[i] - '0')) % 10;
            d2 = (d2 + c * (s[i + 1] - '0')) % 10;
        }
        return d1 == d2;
    }
};
// ---- tests ----
bool brute(string s) {
    while (s.size() > 2) { string t; for (size_t i = 0; i + 1 < s.size(); i++) t += char('0' + (s[i] - '0' + s[i+1] - '0') % 10); s = t; }
    return s[0] == s[1];
}
int main() {
    bool ok = true;
    ok &= Solution().hasSameDigits("3902") == true;
    ok &= Solution().hasSameDigits("34789") == false;
    mt19937 rng(3463);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 3 + rng() % 60; string s; for (int i = 0; i < n; i++) s += char('0' + rng() % 10);
        if (Solution().hasSameDigits(s) != brute(s)) { ok = false; cout << "FAIL 3463 brute " << s << "\n"; }
    }
    cout << (ok ? "OK 3463" : "FAIL 3463") << "\n";
}
