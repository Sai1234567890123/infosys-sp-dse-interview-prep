// LC 3298 Count Substrings That Can Be Rearranged to Contain a String II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long validSubstringCount(string word1, string word2) {
        int need[26] = {0}, missing = 0;          // missing = letters still lacking in the window
        for (char c : word2) if (need[c - 'a']++ == 0) missing++;
        int n = word1.size(), r = 0;              // window is word1[l..r-1]
        long long ans = 0;
        for (int l = 0; l < n; l++) {
            while (r < n && missing > 0) {        // grow until the window covers word2
                if (--need[word1[r] - 'a'] == 0) missing--;
                r++;
            }
            if (missing > 0) break;               // no right end works for this or later l
            ans += n - r + 1;                     // ends r-1, r, ..., n-1 are all valid
            if (need[word1[l] - 'a']++ == 0) missing++;   // drop word1[l] before moving l
        }
        return ans;
    }
};
// ---- tests ----
long long brute(string a, string b) {
    long long c = 0; int n = a.size();
    for (int i = 0; i < n; i++) { int cnt[26] = {0};
        for (int j = i; j < n; j++) { cnt[a[j] - 'a']++; int nd[26] = {0}; for (char ch : b) nd[ch - 'a']++;
            bool f = true; for (int t = 0; t < 26; t++) if (cnt[t] < nd[t]) f = false; c += f; } }
    return c;
}
int main() {
    bool ok = true;
    vector<tuple<string, string, long long>> ex = {{"bcca", "abc", 1}, {"abcabc", "abc", 10}, {"abcabc", "aaabc", 0}};
    for (auto& [a, b, e] : ex) { Solution s; if (s.validSubstringCount(a, b) != e) { ok = false; cout << "FAIL 3298 example\n"; } }
    mt19937 rng(3298);
    for (int it = 0; it < 500 && ok; it++) {
        string a, b; int la = rng() % 12 + 1, lb = rng() % 4 + 1;
        for (int i = 0; i < la; i++) a += char('a' + rng() % 3);
        for (int i = 0; i < lb; i++) b += char('a' + rng() % 3);
        Solution s; if (s.validSubstringCount(a, b) != brute(a, b)) { ok = false; cout << "FAIL 3298 brute\n"; }
    }
    if (ok) cout << "OK 3298\n";
}
