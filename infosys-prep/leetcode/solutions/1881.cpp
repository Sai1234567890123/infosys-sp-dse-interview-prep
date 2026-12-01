// LC 1881 Maximum Value after Insertion
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string maxValue(string n, int x) {
        char d = '0' + x;
        int i = 0, len = n.size();
        if (n[0] == '-') {
            i = 1;
            while (i < len && n[i] <= d) i++;   // negative: want the smallest magnitude, insert before first digit > x
        } else {
            while (i < len && n[i] >= d) i++;   // positive: insert before first digit < x
        }
        return n.substr(0, i) + d + n.substr(i);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](string s, int x, string exp) { string r = Solution().maxValue(s, x); if (r != exp) { ok = false; printf("FAIL 1881 %s %d got %s exp %s\n", s.c_str(), x, r.c_str(), exp.c_str()); } };
    chk("99", 9, "999"); chk("-13", 2, "-123");
    mt19937 rng(6);
    for (int t = 0; t < 400; t++) {   // brute: try every insertion position
        int len = rng() % 6 + 1, x = rng() % 9 + 1; bool neg = rng() % 2;
        string s; for (int i = 0; i < len; i++) s += char('1' + rng() % 9);
        long long best = LLONG_MIN; string bs;
        for (int p = 0; p <= len; p++) { string u = s.substr(0, p) + char('0' + x) + s.substr(p); long long v = stoll(u) * (neg ? -1 : 1); if (v > best) { best = v; bs = (neg ? "-" : "") + u; } }
        chk((neg ? "-" : "") + s, x, bs);
    }
    if (ok) puts("OK 1881");
}
