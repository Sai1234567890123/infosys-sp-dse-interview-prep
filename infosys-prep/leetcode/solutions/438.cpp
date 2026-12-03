// LC 438 Find All Anagrams in a String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        vector<int> res;
        int m = p.size(), n = s.size();
        if (m > n) return res;
        array<int, 26> need{}, win{};
        for (char c : p) need[c - 'a']++;
        for (int i = 0; i < n; i++) {
            win[s[i] - 'a']++;                       // add the new right char
            if (i >= m) win[s[i - m] - 'a']--;       // drop the char that left the window
            if (i >= m - 1 && win == need) res.push_back(i - m + 1);   // 26-entry compare
        }
        return res;
    }
};
// ---- tests ----
vector<int> brute(string s, string p) {
    vector<int> r; sort(p.begin(), p.end());
    for (int i = 0; i + p.size() <= s.size(); i++) { string t = s.substr(i, p.size()); sort(t.begin(), t.end()); if (t == p) r.push_back(i); }
    return r;
}
int main() {
    bool ok = true;
    auto chk = [&](string s, string p, vector<int> exp) { auto r = Solution().findAnagrams(s, p); if (r != exp) { ok = false; printf("FAIL 438 %s %s\n", s.c_str(), p.c_str()); } };
    chk("cbaebabacd", "abc", {0,6}); chk("abab", "ab", {0,1,2});
    mt19937 rng(4);
    for (int t = 0; t < 400; t++) { string s, p; int n = rng() % 12 + 1, m = rng() % 5 + 1; for (int i = 0; i < n; i++) s += 'a' + rng() % 3; for (int i = 0; i < m; i++) p += 'a' + rng() % 3; chk(s, p, brute(s, p)); }
    if (ok) puts("OK 438");
}
