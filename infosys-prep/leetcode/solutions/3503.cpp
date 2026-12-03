// LC 3503 Longest Palindrome After Substring Concatenation I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestPalindrome(string s, string t) {
        int n = s.size(), m = t.size();
        // startS[i] = longest palindrome in s starting at i; endT[j] = longest palindrome in t ending at j
        vector<int> startS(n + 1, 0), endT(m + 1, 0);
        auto spread = [](const string& w, vector<int>& best, bool byStart) {
            int L = w.size();
            for (int c = 0; c < 2 * L - 1; c++)
                for (int l = c / 2, r = l + c % 2; l >= 0 && r < L && w[l] == w[r]; l--, r++) {
                    int idx = byStart ? l : r;
                    best[idx] = max(best[idx], r - l + 1);
                }
        };
        spread(s, startS, true);
        spread(t, endT, false);
        int ans = 0;
        for (int i = 0; i < n; i++) ans = max(ans, startS[i]);   // use only s
        for (int j = 0; j < m; j++) ans = max(ans, endT[j]);     // use only t
        // match[i][j] = length k of the longest run s[i..i+k-1] == reverse(t[j-k+1..j])
        vector<vector<int>> match(n + 2, vector<int>(m + 2, 0));
        for (int i = n - 1; i >= 0; i--)
            for (int j = 0; j < m; j++) {
                if (s[i] != t[j]) continue;
                int k = 1 + (j > 0 ? match[i + 1][j - 1] : 0);
                match[i][j] = k;
                // palindrome = s[i..i+k-1] + (palindrome in the middle) + t[j-k+1..j];
                // the middle piece is either a palindrome of s starting at i+k or of t ending at j-k
                int mid = max(i + k < n ? startS[i + k] : 0, j - k >= 0 ? endT[j - k] : 0);
                ans = max(ans, 2 * k + mid);
            }
        return ans;
    }
};
// ---- tests ----
int brute(const string& s, const string& t) {   // try every pair of substrings
    int best = 0;
    vector<string> A{""}, B{""};
    for (size_t i = 0; i < s.size(); i++) for (size_t l = 1; i + l <= s.size(); l++) A.push_back(s.substr(i, l));
    for (size_t i = 0; i < t.size(); i++) for (size_t l = 1; i + l <= t.size(); l++) B.push_back(t.substr(i, l));
    for (auto &a : A) for (auto &b : B) { string c = a + b; if ((int)c.size() > best && equal(c.begin(), c.end(), c.rbegin())) best = c.size(); }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](string s, string t, int exp) { int r = Solution().longestPalindrome(s, t); if (r != exp) { ok = false; cout << s << " " << t << " got " << r << " exp " << exp << "\n"; } };
    chk("a", "a", 2);
    chk("abc", "def", 1);
    chk("b", "aaaa", 4);
    chk("abcde", "ecdba", 5);
    mt19937 rng(173);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 8, m = 1 + rng() % 8; string s, t;
        for (int i = 0; i < n; i++) s += char('a' + rng() % 3);
        for (int i = 0; i < m; i++) t += char('a' + rng() % 3);
        chk(s, t, brute(s, t));
    }
    cout << (ok ? "OK 3503" : "FAIL 3503") << "\n";
}
