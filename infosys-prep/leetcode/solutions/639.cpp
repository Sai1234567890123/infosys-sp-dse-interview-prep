// LC 639 Decode Ways II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numDecodings(string s) {
        const long long MOD = 1e9 + 7;
        // ways to read one char c as a letter
        auto one = [](char c) -> long long { return c == '*' ? 9 : (c == '0' ? 0 : 1); };
        // ways to read the pair p,c as one letter 10..26
        auto two = [](char p, char c) -> long long {
            if (p == '*' && c == '*') return 15;                  // 11..19 and 21..26
            if (p == '*') return c <= '6' ? 2 : 1;                // 1c and (2c if c<=6)
            if (c == '*') return p == '1' ? 9 : (p == '2' ? 6 : 0);
            if (p == '1') return 1;
            if (p == '2') return c <= '6' ? 1 : 0;
            return 0;
        };
        long long prev2 = 1, prev1 = one(s[0]);                   // dp[i-2], dp[i-1]
        for (size_t i = 1; i < s.size(); i++) {
            long long cur = (one(s[i]) * prev1 + two(s[i - 1], s[i]) * prev2) % MOD;
            prev2 = prev1; prev1 = cur;
        }
        return (int)prev1;
    }
};
// ---- tests ----
long long plain(const string& s) {          // classic Decode Ways for digit strings
    int n = s.size(); vector<long long> dp(n + 1, 0); dp[0] = 1;
    for (int i = 1; i <= n; i++) {
        if (s[i - 1] != '0') dp[i] += dp[i - 1];
        if (i >= 2) { int v = (s[i - 2] - '0') * 10 + (s[i - 1] - '0'); if (s[i - 2] != '0' && v >= 10 && v <= 26) dp[i] += dp[i - 2]; }
    }
    return dp[n];
}
long long brute(string s, size_t pos = 0) {
    if (pos == s.size()) return plain(s);
    if (s[pos] != '*') return brute(s, pos + 1);
    long long t = 0;
    for (char d = '1'; d <= '9'; d++) { s[pos] = d; t += brute(s, pos + 1); }
    return t;
}
int main() {
    bool ok = true;
    auto chk = [&](string s, long long exp) { int r = Solution().numDecodings(s); if (r != exp) { ok = false; cout << s << " got " << r << " exp " << exp << "\n"; } };
    chk("*", 9);
    chk("1*", 18);
    chk("2*", 15);
    mt19937 rng(17);
    const string al = "0123456789**";
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6; string s;
        for (int i = 0; i < n; i++) s += al[rng() % al.size()];
        chk(s, brute(s) % 1000000007LL);
    }
    cout << (ok ? "OK 639" : "FAIL 639") << "\n";
}
