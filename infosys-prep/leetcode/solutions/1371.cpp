// LC 1371 Find the Longest Substring Containing Vowels in Even Counts
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findTheLongestSubstring(string s) {
        // mask bit v = parity of vowel v in the prefix; equal masks at two ends -> every vowel even in between
        vector<int> first(32, INT_MIN);              // first prefix length with this mask
        first[0] = 0;                                // empty prefix
        int mask = 0, best = 0;
        const string vowels = "aeiou";
        for (int i = 0; i < (int)s.size(); i++) {
            size_t v = vowels.find(s[i]);
            if (v != string::npos) mask ^= 1 << v;   // flip that vowel's parity
            if (first[mask] == INT_MIN) first[mask] = i + 1;
            else best = max(best, i + 1 - first[mask]);
        }
        return best;
    }
};
// ---- tests ----
int brute(const string& s) {
    int n = s.size(), best = 0;
    for (int i = 0; i < n; i++) { int c[26] = {0};
        for (int j = i; j < n; j++) { c[s[j] - 'a']++;
            if (c[0] % 2 == 0 && c[4] % 2 == 0 && c[8] % 2 == 0 && c[14] % 2 == 0 && c[20] % 2 == 0) best = max(best, j - i + 1); } }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().findTheLongestSubstring("eleetminicoworoep") == 13;
    ok &= Solution().findTheLongestSubstring("leetcodeisgreat") == 5;
    ok &= Solution().findTheLongestSubstring("bcbcbc") == 6;
    if (!ok) { cout << "FAIL 1371 examples\n"; return 0; }
    mt19937 rng(127);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 20; string s(n, 'a'); for (auto& c : s) c = "aeioubc"[rng() % 7];
        if (Solution().findTheLongestSubstring(s) != brute(s)) { cout << "FAIL 1371 brute\n"; return 0; }
    }
    cout << "OK 1371\n";
}
