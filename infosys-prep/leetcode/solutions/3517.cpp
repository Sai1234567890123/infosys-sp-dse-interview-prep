// LC 3517 Smallest Palindromic Rearrangement I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string smallestPalindrome(string s) {
        vector<int> cnt(26, 0);
        for (char c : s) cnt[c - 'a']++;
        string half, mid;
        for (int c = 0; c < 26; c++) {
            half += string(cnt[c] / 2, char('a' + c));      // left half in sorted order
            if (cnt[c] % 2) mid = string(1, char('a' + c)); // at most one odd letter (s is a palindrome)
        }
        string right(half.rbegin(), half.rend());          // mirror for the right half
        return half + mid + right;
    }
};
// ---- tests ----
string brute(string s) {
    sort(s.begin(), s.end());
    do { string r(s.rbegin(), s.rend()); if (r == s) return s; } while (next_permutation(s.begin(), s.end()));
    return "";
}
int main() {
    bool ok = true;
    ok &= Solution().smallestPalindrome("z") == "z";
    ok &= Solution().smallestPalindrome("babab") == "abbba";
    ok &= Solution().smallestPalindrome("daccad") == "acddca";
    mt19937 rng(149);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 8; string h; for (int i = 0; i < (n + 1) / 2; i++) h += char('a' + rng() % 4);
        string p = h; for (int i = n / 2 - 1; i >= 0; i--) p += h[i];
        if (Solution().smallestPalindrome(p) != brute(p)) ok = false;
    }
    cout << (ok ? "OK 3517" : "FAIL 3517") << "\n";
}
