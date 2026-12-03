// LC 1529 Minimum Suffix Flips
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minFlips(string target) {
        int flips = 0;
        char cur = '0';                 // current value of the suffix being scanned
        for (char c : target)
            if (c != cur) { flips++; cur = c; }   // a change in target needs one suffix flip here
        return flips;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](string s, int exp) { int r = Solution().minFlips(s); if (r != exp) { ok = false; printf("FAIL 1529 %s got %d exp %d\n", s.c_str(), r, exp); } };
    chk("10111", 3); chk("101", 3); chk("00000", 0);
    for (int n = 1; n <= 8; n++) {   // brute: BFS from all zeros
        vector<int> d(1 << n, -1); d[0] = 0; queue<int> q; q.push(0); int full = (1 << n) - 1;
        while (!q.empty()) { int u = q.front(); q.pop(); for (int i = 0; i < n; i++) { int v = u ^ (full >> i); if (d[v] < 0) { d[v] = d[u] + 1; q.push(v); } } }
        for (int m = 0; m <= full; m++) { string s(n, '0'); for (int i = 0; i < n; i++) if (m >> (n - 1 - i) & 1) s[i] = '1'; chk(s, d[m]); }
    }
    if (ok) puts("OK 1529");
}
