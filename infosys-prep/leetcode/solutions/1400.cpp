// LC 1400 Construct K Palindrome Strings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canConstruct(string s, int k) {
        if (k > (int)s.size()) return false;   // each palindrome needs at least one character
        int cnt[26] = {0};
        for (char c : s) cnt[c - 'a']++;
        int odd = 0;
        for (int c : cnt) odd += c % 2;
        // every odd-count letter needs its own palindrome centre; extra pairs can always be split off
        return odd <= k;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](string s, int k, bool exp) { if (Solution().canConstruct(s, k) != exp) { ok = false; printf("FAIL 1400 %s %d\n", s.c_str(), k); } };
    chk("annabelle", 2, true); chk("leetcode", 3, false); chk("true", 4, true);
    mt19937 rng(16);
    for (int t = 0; t < 300; t++) {   // brute: assign every character to one of k groups
        int n = rng() % 6 + 1, k = rng() % 5 + 1; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 3);
        bool any = false; int total = 1; for (int i = 0; i < n; i++) total *= k;
        for (int code = 0; code < total && !any; code++) {
            vector<array<int,3>> g(k, {0,0,0}); vector<int> sz(k, 0); int c = code;
            for (int i = 0; i < n; i++) { g[c % k][s[i] - 'a']++; sz[c % k]++; c /= k; }
            bool good = true; for (int j = 0; j < k; j++) { int o = 0; for (int x : g[j]) o += x % 2; if (sz[j] == 0 || o > 1) good = false; }
            any = good;
        }
        chk(s, k, any);
    }
    if (ok) puts("OK 1400");
}
