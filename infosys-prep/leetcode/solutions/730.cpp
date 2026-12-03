// LC 730 Count Different Palindromic Subsequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countPalindromicSubsequences(string s) {
        const int MOD = 1e9 + 7;
        int n = s.size();
        // nxt[i] = next index > i with the same char, prv[i] = previous index < i with the same char
        vector<int> nxt(n, n), prv(n, -1), last(26, -1);
        for (int i = 0; i < n; i++) { prv[i] = last[s[i] - 'a']; last[s[i] - 'a'] = i; }
        fill(last.begin(), last.end(), n);
        for (int i = n - 1; i >= 0; i--) { nxt[i] = last[s[i] - 'a']; last[s[i] - 'a'] = i; }
        // dp[i][j] = distinct non-empty palindromic subsequences inside s[i..j]
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int i = n - 1; i >= 0; i--) {
            dp[i][i] = 1;
            for (int j = i + 1; j < n; j++) {
                long long v;
                if (s[i] != s[j]) {
                    // inclusion-exclusion: palindromes cannot use both ends
                    v = (long long)dp[i + 1][j] + dp[i][j - 1] - dp[i + 1][j - 1];
                } else {
                    int lo = nxt[i], hi = prv[j];                 // same char strictly inside (i, j)
                    long long inner = (i + 1 <= j - 1) ? dp[i + 1][j - 1] : 0;
                    // each inner palindrome P gives P and cPc; plus new "c" and "cc"
                    if (lo > hi) v = 2 * inner + 2;              // no c inside: "c" and "cc" are new
                    else if (lo == hi) v = 2 * inner + 1;        // one c inside: only "cc" is new
                    else v = 2 * inner - dp[lo + 1][hi - 1];     // cPc for P inside (lo,hi) was already counted
                }
                dp[i][j] = (int)(((v % MOD) + MOD) % MOD);
            }
        }
        return dp[0][n - 1];
    }
};
// ---- tests ----
int brute(const string& s) {
    int n = s.size(); set<string> st;
    for (int mask = 1; mask < (1 << n); mask++) {
        string u; for (int i = 0; i < n; i++) if (mask >> i & 1) u += s[i];
        string r(u.rbegin(), u.rend()); if (u == r) st.insert(u);
    }
    return st.size();
}
int main() {
    bool ok = true;
    auto chk = [&](string s, int exp) { int r = Solution().countPalindromicSubsequences(s); if (r != exp) { ok = false; cout << s << " got " << r << " exp " << exp << "\n"; } };
    chk("bccb", 6);
    chk("abcdabcdabcdabcdabcdabcdabcdabcddcbadcbadcbadcbadcbadcbadcbadcba", 104860361);
    mt19937 rng(19);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 13; string s;
        for (int i = 0; i < n; i++) s += char('a' + rng() % 4);
        chk(s, brute(s));
    }
    cout << (ok ? "OK 730" : "FAIL 730") << "\n";
}
