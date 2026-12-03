// LC 2117 Abbreviating the Product of a Range
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string abbreviateProduct(int left, int right) {
        // 1) trailing zeros C = min(#factors of 2, #factors of 5)
        long long c2 = 0, c5 = 0;
        for (int i = left; i <= right; i++) {
            for (int x = i; x % 2 == 0; x /= 2) c2++;
            for (int x = i; x % 5 == 0; x /= 5) c5++;
        }
        long long C = min(c2, c5), r2 = C, r5 = C;   // how many 2s and 5s still to strip
        // 2) product without those 2s/5s: keep it mod 1e10 plus a flag "it reached 1e10"
        const long long LIM = 10000000000LL;
        long long suf = 1; bool big = false;
        long double pre = 1;                         // leading digits, kept as a float in [1, 1e12)
        for (int i = left; i <= right; i++) {
            long long x = i;
            while (r2 > 0 && x % 2 == 0) { x /= 2; r2--; }
            while (r5 > 0 && x % 5 == 0) { x /= 5; r5--; }
            suf *= x;
            if (suf >= LIM) { big = true; suf %= LIM; }
            pre *= i;                                // leading digits are unaffected by trailing zeros
            while (pre >= 1e12L) pre /= 10;
        }
        if (!big) return to_string(suf) + "e" + to_string(C);   // at most 10 digits: write it fully
        while (pre >= 100000) pre /= 10;             // first 5 digits
        string first = to_string((long long)pre);
        string last = to_string(suf % 100000);
        last = string(5 - last.size(), '0') + last;  // keep inner zeros of the last 5 digits
        return first + "..." + last + "e" + to_string(C);
    }
};
// ---- tests ----
string brute(int l, int r) {                        // exact big-integer product, base 1e9
    vector<long long> d{1}; const long long B = 1000000000;
    for (int i = l; i <= r; i++) {
        long long carry = 0;
        for (auto& x : d) { long long v = x * i + carry; x = v % B; carry = v / B; }
        while (carry) { d.push_back(carry % B); carry /= B; }
    }
    string s = to_string(d.back());
    for (int k = (int)d.size() - 2; k >= 0; k--) { string t = to_string(d[k]); s += string(9 - t.size(), '0') + t; }
    int C = 0; while (s.back() == '0') { s.pop_back(); C++; }
    if (s.size() > 10) s = s.substr(0, 5) + "..." + s.substr(s.size() - 5);
    return s + "e" + to_string(C);
}
int main() {
    bool ok = true;
    ok &= Solution().abbreviateProduct(1, 4) == "24e0";
    ok &= Solution().abbreviateProduct(2, 11) == "399168e2";
    ok &= Solution().abbreviateProduct(371, 375) == "7219856259e3";
    if (!ok) { cout << "FAIL 2117 examples\n"; return 0; }
    mt19937 rng(17);
    for (int it = 0; it < 300; it++) {
        int l = 1 + rng() % 3000, r = l + rng() % (it < 150 ? 20 : 600); r = min(r, 10000);
        if (Solution().abbreviateProduct(l, r) != brute(l, r)) { cout << "FAIL 2117 brute " << l << " " << r << "\n"; return 0; }
    }
    if (Solution().abbreviateProduct(1, 10000) != brute(1, 10000)) { cout << "FAIL 2117 full\n"; return 0; }
    cout << "OK 2117\n";
}
