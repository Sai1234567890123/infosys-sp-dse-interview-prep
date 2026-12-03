// LC 2131 Longest Palindrome by Concatenating Two Letter Words
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestPalindrome(vector<string>& words) {
        int cnt[26][26] = {};                       // cnt[a][b] = how many times word "ab" appears
        for (auto &w : words) cnt[w[0] - 'a'][w[1] - 'a']++;
        int len = 0; bool center = false;
        for (int a = 0; a < 26; a++) {
            // "aa"-type words: use them in mirrored pairs, one odd leftover can sit in the middle
            len += (cnt[a][a] / 2) * 4;
            if (cnt[a][a] % 2) center = true;
            for (int b = a + 1; b < 26; b++)        // "ab" pairs with "ba" (count each pair once)
                len += min(cnt[a][b], cnt[b][a]) * 4;
        }
        return len + (center ? 2 : 0);
    }
};
// ---- tests ----
int best;
void rec(vector<string> &w, vector<int> &used, string cur) {
    string r = cur; reverse(r.begin(), r.end());
    if (r == cur) best = max(best, (int)cur.size());
    for (size_t i = 0; i < w.size(); i++) if (!used[i]) { used[i] = 1; rec(w, used, cur + w[i]); used[i] = 0; }
}
int brute(vector<string> w) { best = 0; vector<int> used(w.size(), 0); rec(w, used, ""); return best; }
int main() {
    bool ok = true;
    { vector<string> w{"lc","cl","gg"}; ok &= Solution().longestPalindrome(w) == 6; }
    { vector<string> w{"ab","ty","yt","lc","cl","ab"}; ok &= Solution().longestPalindrome(w) == 8; }
    { vector<string> w{"cc","ll","xx"}; ok &= Solution().longestPalindrome(w) == 2; }
    mt19937 rng(17);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 6; vector<string> w(n, "aa");
        for (auto &s : w) { s[0] = 'a' + rng() % 3; s[1] = 'a' + rng() % 3; }
        if (Solution().longestPalindrome(w) != brute(w)) { ok = false; cout << "FAIL 2131 case\n"; }
    }
    cout << (ok ? "OK 2131" : "FAIL 2131") << "\n";
}
