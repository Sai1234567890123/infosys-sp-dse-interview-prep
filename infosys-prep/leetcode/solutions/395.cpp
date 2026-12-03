// LC 395 Longest Substring with At Least K Repeating Characters
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestSubstring(string s, int k) {
        int n = s.size(), best = 0;
        // Fix the number of distinct letters U in the window (1..26); then the window rule is monotone.
        for (int U = 1; U <= 26; U++) {
            int cnt[26] = {0}, distinct = 0, atLeastK = 0;
            for (int l = 0, r = 0; r < n; r++) {
                int c = s[r] - 'a';
                if (cnt[c]++ == 0) distinct++;
                if (cnt[c] == k) atLeastK++;
                while (distinct > U) {                // too many letters: shrink from the left
                    int d = s[l++] - 'a';
                    if (cnt[d] == k) atLeastK--;
                    if (--cnt[d] == 0) distinct--;
                }
                if (distinct == U && atLeastK == U) best = max(best, r - l + 1);   // every letter appears >= k times
            }
        }
        return best;
    }
};
// ---- tests ----
int brute(string s, int k) {
    int n = s.size(), best = 0;
    for (int i = 0; i < n; i++) { int c[26] = {0};
        for (int j = i; j < n; j++) { c[s[j]-'a']++; bool g = true; for (int t = 0; t < 26; t++) if (c[t] && c[t] < k) g = false; if (g) best = max(best, j - i + 1); } }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](string s, int k, int exp) { int r = Solution().longestSubstring(s, k); if (r != exp) { ok = false; printf("FAIL 395 %s k=%d got %d exp %d\n", s.c_str(), k, r, exp); } };
    chk("aaabb", 3, 3); chk("ababbc", 2, 5);
    mt19937 rng(2);
    for (int t = 0; t < 400; t++) { int n = rng() % 15 + 1; string s; for (int i = 0; i < n; i++) s += 'a' + rng() % 4; int k = rng() % 4 + 1; chk(s, k, brute(s, k)); }
    if (ok) puts("OK 395");
}
