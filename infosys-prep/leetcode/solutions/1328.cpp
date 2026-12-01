// LC 1328 Break a Palindrome
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string breakPalindrome(string palindrome) {
        int n = palindrome.size();
        if (n == 1) return "";                       // any single letter is a palindrome
        for (int i = 0; i < n / 2; i++)              // first half only: the middle char changes nothing
            if (palindrome[i] != 'a') { palindrome[i] = 'a'; return palindrome; }
        palindrome[n - 1] = 'b';                     // all 'a' (except maybe middle): bump the last char
        return palindrome;
    }
};
// ---- tests ----
string brute(string p) {
    string best = "";
    for (size_t i = 0; i < p.size(); i++) for (char c = 'a'; c <= 'z'; c++) {
        if (c == p[i]) continue;
        string t = p; t[i] = c; string r(t.rbegin(), t.rend());
        if (t != r && (best.empty() || t < best)) best = t;
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().breakPalindrome("abccba") == "aaccba";
    ok &= Solution().breakPalindrome("a") == "";
    mt19937 rng(59);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 7; string h; for (int i = 0; i < (n + 1) / 2; i++) h += char('a' + rng() % 3);
        string p = h; for (int i = n / 2 - 1; i >= 0; i--) p += h[i];
        if (Solution().breakPalindrome(p) != brute(p)) ok = false;
    }
    cout << (ok ? "OK 1328" : "FAIL 1328") << "\n";
}
