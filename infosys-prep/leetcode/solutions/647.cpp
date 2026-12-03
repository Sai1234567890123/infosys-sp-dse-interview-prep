// LC 647 Palindromic Substrings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countSubstrings(string s) {
        int n = s.size(), total = 0;
        for (int c = 0; c < 2 * n - 1; c++) {      // 2n-1 centres: on a char (even c) or between two chars (odd c)
            int l = c / 2, r = l + c % 2;
            while (l >= 0 && r < n && s[l] == s[r]) {
                total++;                           // every successful expansion is one more palindrome
                l--; r++;
            }
        }
        return total;
    }
};
// ---- tests ----
int brute(const string& s) {
    int n = s.size(), c = 0;
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) { string t = s.substr(i, j - i + 1); if (equal(t.begin(), t.end(), t.rbegin())) c++; }
    return c;
}
int main() {
    bool ok = true;
    auto chk = [&](string s, int exp) { int r = Solution().countSubstrings(s); if (r != exp) { ok = false; cout << s << " got " << r << " exp " << exp << "\n"; } };
    chk("abc", 3);
    chk("aaa", 6);
    mt19937 rng(47);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 3);
        chk(s, brute(s));
    }
    cout << (ok ? "OK 647" : "FAIL 647") << "\n";
}
