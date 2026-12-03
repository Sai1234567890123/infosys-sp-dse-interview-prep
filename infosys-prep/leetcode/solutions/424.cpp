// LC 424 Longest Repeating Character Replacement
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int characterReplacement(string s, int k) {
        int cnt[26] = {0}, maxf = 0, l = 0, best = 0;
        for (int r = 0; r < (int)s.size(); r++) {
            maxf = max(maxf, ++cnt[s[r] - 'A']);     // most frequent letter seen in a window
            // window needs (len - maxf) replacements; if too many, slide (window never shrinks)
            if (r - l + 1 - maxf > k) cnt[s[l++] - 'A']--;
            best = max(best, r - l + 1);
        }
        return best;
    }
};
// ---- tests ----
int brute(string s, int k) {
    int n = s.size(), best = 0;
    for (int i = 0; i < n; i++) { int c[26] = {0}, m = 0;
        for (int j = i; j < n; j++) { m = max(m, ++c[s[j]-'A']); if (j - i + 1 - m <= k) best = max(best, j - i + 1); } }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](string s, int k, int exp) { int r = Solution().characterReplacement(s, k); if (r != exp) { ok = false; printf("FAIL 424 %s k=%d got %d exp %d\n", s.c_str(), k, r, exp); } };
    chk("ABAB", 2, 4); chk("AABABBA", 1, 4);
    mt19937 rng(3);
    for (int t = 0; t < 400; t++) { int n = rng() % 15 + 1; string s; for (int i = 0; i < n; i++) s += 'A' + rng() % 3; int k = rng() % (n + 1); chk(s, k, brute(s, k)); }
    if (ok) puts("OK 424");
}
