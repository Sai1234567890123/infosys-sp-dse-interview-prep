// LC 1297 Maximum Number of Occurrences of a Substring
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxFreq(string s, int maxLetters, int minSize, int maxSize) {
        // Any valid longer substring contains a valid substring of length minSize that occurs
        // at least as often, so only windows of length minSize matter.
        unordered_map<string, int> cnt;
        int freq[26] = {0}, distinct = 0, best = 0, n = s.size();
        for (int i = 0; i < n; i++) {
            if (freq[s[i] - 'a']++ == 0) distinct++;
            if (i >= minSize && --freq[s[i - minSize] - 'a'] == 0) distinct--;
            if (i >= minSize - 1 && distinct <= maxLetters)
                best = max(best, ++cnt[s.substr(i - minSize + 1, minSize)]);
        }
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    if (s.maxFreq("aababcaab", 2, 3, 4) != 2) ok = false;
    if (s.maxFreq("aaaa", 1, 3, 3) != 2) ok = false;
    mt19937 rng(3);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 12 + 1; string str(n, 'a'); for (auto &c : str) c = 'a' + rng() % 3;
        int ml = rng() % 3 + 1, mn = rng() % n + 1, mx = mn + rng() % (n - mn + 1);
        map<string, int> c; int e = 0;
        for (int L = mn; L <= mx; L++) for (int i = 0; i + L <= n; i++) { string sub = str.substr(i, L); if ((int)set<char>(sub.begin(), sub.end()).size() <= ml) e = max(e, ++c[sub]); }
        if (s.maxFreq(str, ml, mn, mx) != e) ok = false;
    }
    puts(ok ? "OK 1297" : "FAIL 1297");
}
