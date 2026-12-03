// LC 1017 Convert to Base -2
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string baseNeg2(int n) {
        if (n == 0) return "0";
        long long x = n;
        string s;
        while (x != 0) {
            int bit = x & 1;            // remainder must be 0 or 1 (x & 1 works for negatives too)
            s += char('0' + bit);
            x = (x - bit) / -2;         // exact division: (x - bit) is even
        }
        reverse(s.begin(), s.end());   // digits were produced lowest first
        return s;
    }
};
// ---- tests ----
long long evalNeg2(const string &s) {
    long long v = 0; for (char c : s) v = v * -2 + (c - '0'); return v;
}
int main() {
    bool ok = true;
    ok &= Solution().baseNeg2(2) == "110";
    ok &= Solution().baseNeg2(3) == "111";
    ok &= Solution().baseNeg2(4) == "100";
    ok &= Solution().baseNeg2(0) == "0";
    mt19937 rng(31);
    for (int it = 0; it < 20000 && ok; it++) {
        int n = it < 10000 ? it : (int)(rng() % 1000000001);
        string s = Solution().baseNeg2(n);
        if (evalNeg2(s) != n || (s.size() > 1 && s[0] == '0')) { ok = false; cout << "FAIL 1017 " << n << "\n"; }
    }
    cout << (ok ? "OK 1017" : "FAIL 1017") << "\n";
}
