// LC 2730 Find the Longest Semi-Repetitive Substring
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestSemiRepetitiveSubstring(string s) {
        int n = s.size(), l = 0, pairs = 0, best = 1;
        for (int r = 1; r < n; r++) {
            if (s[r] == s[r - 1]) pairs++;          // new adjacent equal pair (r-1, r)
            while (pairs > 1) {                     // shrink until at most one pair remains
                if (s[l] == s[l + 1]) pairs--;      // pair (l, l+1) leaves the window
                l++;
            }
            best = max(best, r - l + 1);
        }
        return best;
    }
};
// ---- tests ----
int brute(const string& s) {
    int n = s.size(), best = 0;
    for (int i = 0; i < n; i++)
        for (int j = i; j < n; j++) {
            int c = 0;
            for (int k = i + 1; k <= j; k++) c += s[k] == s[k - 1];
            if (c <= 1) best = max(best, j - i + 1);
        }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](string s, int exp) {
        int got = Solution().longestSemiRepetitiveSubstring(s);
        if (got != exp) { ok = false; cout << "FAIL 2730 " << s << " got " << got << " exp " << exp << "\n"; }
    };
    chk("52233", 4); chk("5494", 4); chk("1111111", 2);
    mt19937 rng(5);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 12; string s;
        for (int i = 0; i < n; i++) s += char('0' + rng() % 3);
        chk(s, brute(s));
    }
    cout << (ok ? "OK 2730" : "FAIL 2730") << "\n";
}
