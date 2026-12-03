// LC 3472 Longest Palindromic Subsequence After at Most K Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestPalindromicSubsequence(string s, int k) {
        int n = s.size();
        auto cost = [](char a, char b) { int d = abs(a - b); return min(d, 26 - d); };   // cyclic distance
        // dp[j][c] for the current i: best palindrome length in s[i..j] using at most c operations
        vector<vector<int>> nxt(n, vector<int>(k + 1, 0)), cur(n, vector<int>(k + 1, 0));
        for (int i = n - 1; i >= 0; i--) {          // nxt holds row i + 1
            for (int c = 0; c <= k; c++) cur[i][c] = 1;   // a single character
            for (int j = i + 1; j < n; j++) {
                int need = cost(s[i], s[j]);
                for (int c = 0; c <= k; c++) {
                    int best = max(nxt[j][c], cur[j - 1][c]);       // skip s[i] or skip s[j]
                    if (c >= need) {                                 // pair s[i] with s[j]
                        int inner = (i + 1 <= j - 1) ? nxt[j - 1][c - need] : 0;
                        best = max(best, inner + 2);
                    }
                    cur[j][c] = best;
                }
            }
            swap(cur, nxt);
        }
        return nxt[n - 1][k];
    }
};
// ---- tests ----
int brute(const string& s, int k) {
    int n = s.size(), best = 0;
    for (int m = 1; m < (1 << n); m++) {
        string t; for (int i = 0; i < n; i++) if (m >> i & 1) t += s[i];
        int c = 0; for (int a = 0, b = t.size() - 1; a < b; a++, b--) { int d = abs(t[a] - t[b]); c += min(d, 26 - d); }
        if (c <= k) best = max(best, (int)t.size());
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().longestPalindromicSubsequence("abced", 2) == 3;
    ok &= Solution().longestPalindromicSubsequence("aaazzz", 4) == 6;
    mt19937 rng(28);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 9, k = 1 + rng() % 8; string s;
        for (int i = 0; i < n; i++) s += char(rng() % 2 ? 'a' + rng() % 5 : 'z' - rng() % 5);
        if (Solution().longestPalindromicSubsequence(s, k) != brute(s, k)) { ok = false; cout << s << " " << k << "\n"; }
    }
    { string s(200, 'a'); for (int i = 0; i < 200; i++) s[i] = 'a' + rng() % 26; Solution().longestPalindromicSubsequence(s, 200); }
    cout << (ok ? "OK 3472" : "FAIL 3472") << "\n";
}
