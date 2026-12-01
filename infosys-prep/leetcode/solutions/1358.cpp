// LC 1358 Number of Substrings Containing All Three Characters
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfSubstrings(string s) {
        int last[3] = {-1, -1, -1};   // last index where a, b, c appeared
        int ans = 0;
        for (int r = 0; r < (int)s.size(); r++) {
            last[s[r] - 'a'] = r;
            // substring [l..r] has all three iff l <= min(last); so l can be 0..min(last)
            ans += min({last[0], last[1], last[2]}) + 1;
        }
        return ans;
    }
};
// ---- tests ----
int brute(string s) { int n = s.size(), r = 0; for (int i = 0; i < n; i++) { int m = 0; for (int j = i; j < n; j++) { m |= 1 << (s[j]-'a'); if (m == 7) r++; } } return r; }
int main() {
    bool ok = true;
    auto chk = [&](string s, int exp) { int r = Solution().numberOfSubstrings(s); if (r != exp) { ok = false; printf("FAIL 1358 %s got %d exp %d\n", s.c_str(), r, exp); } };
    chk("abcabc", 10); chk("aaacb", 3); chk("abc", 1);
    mt19937 rng(11);
    for (int t = 0; t < 400; t++) { int n = rng() % 12 + 3; string s; for (int i = 0; i < n; i++) s += 'a' + rng() % 3; chk(s, brute(s)); }
    if (ok) puts("OK 1358");
}
