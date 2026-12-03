// LC 115 Distinct Subsequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numDistinct(string s, string t) {
        int m = t.size();
        // dp[j] = ways to form t[0..j) from the part of s scanned so far.
        // unsigned arithmetic: intermediate counts can exceed 64 bits on some tests,
        // but wrap-around (mod 2^32) still gives the right final answer because it fits in 32 bits.
        vector<unsigned int> dp(m + 1, 0);
        dp[0] = 1;                                   // empty t: one way
        for (char c : s)
            for (int j = m; j >= 1; j--)             // go right-to-left so each s char is used once
                if (t[j - 1] == c) dp[j] += dp[j - 1];
        return (int)dp[m];
    }
};
// ---- tests ----
int brute(const string& s, const string& t) {
    int n = s.size(), c = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        string u; for (int i = 0; i < n; i++) if (mask >> i & 1) u += s[i];
        if (u == t) c++;
    }
    return c;
}
int main() {
    bool ok = true;
    auto chk = [&](string s, string t, int exp) { int r = Solution().numDistinct(s, t); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk("rabbbit", "rabbit", 3);
    chk("babgbag", "bag", 5);
    mt19937 rng(11);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12, m = 1 + rng() % 4; string s, t;
        for (int i = 0; i < n; i++) s += char('a' + rng() % 2);
        for (int i = 0; i < m; i++) t += char('a' + rng() % 2);
        chk(s, t, brute(s, t));
    }
    cout << (ok ? "OK 115" : "FAIL 115") << "\n";
}
