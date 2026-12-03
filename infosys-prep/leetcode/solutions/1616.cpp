// LC 1616 Split Two Strings to Make Palindrome
#include <bits/stdc++.h>
using namespace std;
class Solution {
    bool isPal(const string& s, int i, int j) {
        while (i < j && s[i] == s[j]) { i++; j--; }
        return i >= j;
    }
    // can prefix of x + suffix of y be a palindrome?
    bool check(const string& x, const string& y) {
        int i = 0, j = x.size() - 1;
        while (i < j && x[i] == y[j]) { i++; j--; }   // match x's front with y's back as far as possible
        // the untouched middle x[i..j] or y[i..j] must itself be a palindrome
        return isPal(x, i, j) || isPal(y, i, j);
    }
public:
    bool checkPalindromeFormation(string a, string b) {
        return check(a, b) || check(b, a);
    }
};
// ---- tests ----
bool brute(const string& a, const string& b) {
    int n = a.size();
    auto pal = [](const string& s) { return equal(s.begin(), s.end(), s.rbegin()); };
    for (int k = 0; k <= n; k++)
        if (pal(a.substr(0, k) + b.substr(k)) || pal(b.substr(0, k) + a.substr(k))) return true;
    return false;
}
int main() {
    bool ok = true;
    auto chk = [&](string a, string b, bool want, const char* tag) {
        bool r = Solution().checkPalindromeFormation(a, b);
        if (r != want) { ok = false; cout << "FAIL 1616 " << tag << " " << a << " " << b << "\n"; }
    };
    chk("x", "y", true, "ex1");
    chk("xbdef", "xecab", false, "ex2");
    chk("ulacfd", "jizalu", true, "ex3");
    mt19937 rng(89);
    for (int it = 0; it < 800 && ok; it++) {
        int n = 1 + rng() % 9, al = 1 + rng() % 3;
        string a(n, 'a'), b(n, 'a');
        for (auto& c : a) c = 'a' + rng() % al;
        for (auto& c : b) c = 'a' + rng() % al;
        chk(a, b, brute(a, b), "brute");
    }
    cout << (ok ? "OK 1616" : "FAIL 1616") << "\n";
}
