// LC 5 Longest Palindromic Substring
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string longestPalindrome(string s) {
        int n = s.size(), bestL = 0, bestLen = 1;
        // grow a palindrome outward from centre (l, r); returns its length
        auto expand = [&](int l, int r) {
            while (l >= 0 && r < n && s[l] == s[r]) { l--; r++; }
            return r - l - 1;
        };
        for (int c = 0; c < n; c++) {
            int odd = expand(c, c);          // centre on a character
            int even = expand(c, c + 1);     // centre between two characters
            int len = max(odd, even);
            if (len > bestLen) { bestLen = len; bestL = c - (len - 1) / 2; }
        }
        return s.substr(bestL, bestLen);
    }
};
// ---- tests ----
bool isPal(const string& t) { return equal(t.begin(), t.end(), t.rbegin()); }
int bruteLen(const string& s) {
    int n = s.size(), b = 0;
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) if (isPal(s.substr(i, j - i + 1))) b = max(b, j - i + 1);
    return b;
}
bool valid(const string& s, const string& r) { return isPal(r) && s.find(r) != string::npos && (int)r.size() == bruteLen(s); }
int main() {
    bool ok = true;
    { string r = Solution().longestPalindrome("babad"); if (r != "bab" && r != "aba") { ok = false; cout << "ex1 " << r << "\n"; } }
    { string r = Solution().longestPalindrome("cbbd"); if (r != "bb") { ok = false; cout << "ex2 " << r << "\n"; } }
    mt19937 rng(43);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 3);
        if (!valid(s, Solution().longestPalindrome(s))) { ok = false; cout << "bad " << s << "\n"; }
    }
    cout << (ok ? "OK 5" : "FAIL 5") << "\n";
}
