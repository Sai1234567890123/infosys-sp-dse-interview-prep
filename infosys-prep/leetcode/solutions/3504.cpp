// LC 3504 Longest Palindrome After Substring Concatenation II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestPalindrome(string s, string t) {
        int n = s.size(), m = t.size();
        // palS[i] = longest palindrome in s starting at i, palT[j] = longest palindrome in t ending at j
        vector<int> palS(n + 1, 0), palT(m, 0);
        for (int c = 0; c < 2 * n - 1; c++)                  // expand around every center of s
            for (int l = c / 2, r = l + c % 2; l >= 0 && r < n && s[l] == s[r]; l--, r++)
                palS[l] = max(palS[l], r - l + 1);
        for (int c = 0; c < 2 * m - 1; c++)                  // same for t
            for (int l = c / 2, r = l + c % 2; l >= 0 && r < m && t[l] == t[r]; l--, r++)
                palT[r] = max(palT[r], r - l + 1);
        int ans = max(*max_element(palS.begin(), palS.end()), *max_element(palT.begin(), palT.end()));
        // dp[i][j] = longest k with s[i-k+1..i] == reverse(t[j..j+k-1])  (outer matching part)
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));   // dp row i+1 for s index i, col j for t index j
        for (int i = 0; i < n; i++)
            for (int j = m - 1; j >= 0; j--) {
                if (s[i] != t[j]) continue;
                dp[i + 1][j] = dp[i][j + 1] + 1;
                int mid = max(palS[i + 1], j > 0 ? palT[j - 1] : 0);   // palindrome in the middle
                ans = max(ans, 2 * dp[i + 1][j] + mid);
            }
        return ans;
    }
};
// ---- tests ----
bool isPal(const string& x) { return equal(x.begin(), x.end(), x.rbegin()); }
int brute(const string& s, const string& t) {
    int best = 0;
    for (int a = 0; a <= (int)s.size(); a++) for (int b = a; b <= (int)s.size(); b++)
        for (int c = 0; c <= (int)t.size(); c++) for (int d = c; d <= (int)t.size(); d++) {
            string x = s.substr(a, b - a) + t.substr(c, d - c);
            if (isPal(x)) best = max(best, (int)x.size());
        }
    return best;
}
int main() {
    bool ok = true;
    vector<string> S = {"a","abc","b","abcde"}, T = {"a","def","aaaa","ecdba"}; vector<int> out = {2,1,4,5};
    for (int i = 0; i < 4; i++) if (Solution().longestPalindrome(S[i], T[i]) != out[i]) { ok = false; cout << "FAIL 3504 ex" << i + 1 << "\n"; }
    mt19937 rng(3504);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 7 + 1, m = rng() % 7 + 1, al = rng() % 3 + 1; string s, t;
        for (int i = 0; i < n; i++) s += char('a' + rng() % al);
        for (int i = 0; i < m; i++) t += char('a' + rng() % al);
        if (Solution().longestPalindrome(s, t) != brute(s, t)) { ok = false; cout << "FAIL 3504 brute " << s << " " << t << "\n"; }
    }
    if (ok) cout << "OK 3504\n";
}
