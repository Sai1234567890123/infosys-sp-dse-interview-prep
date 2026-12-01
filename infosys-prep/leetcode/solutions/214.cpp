// LC 214 Shortest Palindrome
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string shortestPalindrome(string s) {
        string rev(s.rbegin(), s.rend());
        // the longest palindromic prefix of s = longest prefix of s that is also a suffix of rev(s);
        // KMP prefix function on s + '#' + rev gives it at the last position
        string t = s + "#" + rev;
        vector<int> pi(t.size(), 0);
        for (size_t i = 1; i < t.size(); i++) {
            int k = pi[i - 1];
            while (k && t[i] != t[k]) k = pi[k - 1];
            if (t[i] == t[k]) k++;
            pi[i] = k;
        }
        int keep = t.empty() ? 0 : pi.back();
        // prepend the reverse of what is left after the palindromic prefix
        return rev.substr(0, s.size() - keep) + s;
    }
};
// ---- tests ----
string brute(const string& s) {
    for (int k = s.size(); k >= 0; k--) {
        string p = s.substr(0, k), q(p.rbegin(), p.rend());
        if (p == q) { string rest = s.substr(k); return string(rest.rbegin(), rest.rend()) + s; }
    }
    return s;
}
int main() {
    bool ok = true;
    if (Solution().shortestPalindrome("aacecaaa") != "aaacecaaa") { ok = false; cout << "FAIL 214 ex1\n"; }
    if (Solution().shortestPalindrome("abcd") != "dcbabcd") { ok = false; cout << "FAIL 214 ex2\n"; }
    if (Solution().shortestPalindrome("") != "") { ok = false; cout << "FAIL 214 empty\n"; }
    mt19937 rng(30);
    for (int t = 0; t < 1000 && ok; t++) {
        int n = rng() % 12; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 2);
        if (brute(s) != Solution().shortestPalindrome(s)) { ok = false; cout << "FAIL 214 brute " << s << "\n"; }
    }
    if (ok) cout << "OK 214\n";
}
