// LC 3297 Count Substrings That Can Be Rearranged to Contain a String I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long validSubstringCount(string word1, string word2) {
        // valid  <=>  substring has at least as many of each letter as word2
        int need[26] = {0}, missing = 0;          // missing = letters (with multiplicity) still lacking
        for (char c : word2) { need[c - 'a']++; missing++; }
        int n = word1.size(), right = 0;
        long long ans = 0;
        for (int left = 0; left < n; left++) {
            while (right < n && missing > 0) {     // grow until window [left, right) covers word2
                if (need[word1[right] - 'a']-- > 0) missing--;
                right++;
            }
            if (missing == 0) ans += n - right + 1;  // any end >= right-1 works
            if (need[word1[left] - 'a']++ >= 0) missing++;  // drop word1[left]
        }
        return ans;
    }
};
// ---- tests ----
long long brute(string a, string b) {
    int nb[26] = {0}; for (char c : b) nb[c - 'a']++; long long r = 0;
    for (size_t i = 0; i < a.size(); i++) { int f[26] = {0}; for (size_t j = i; j < a.size(); j++) { f[a[j] - 'a']++; bool g = true; for (int c = 0; c < 26; c++) if (f[c] < nb[c]) g = false; r += g; } }
    return r;
}
int main() {
    bool ok = true;
    ok &= Solution().validSubstringCount("bcca", "abc") == 1;
    ok &= Solution().validSubstringCount("abcabc", "abc") == 10;
    ok &= Solution().validSubstringCount("abcabc", "aaabc") == 0;
    mt19937 rng(32);
    for (int t = 0; t < 400 && ok; t++) { string a(1 + rng() % 10, 'a'), b(1 + rng() % 4, 'a'); for (auto& c : a) c = 'a' + rng() % 3; for (auto& c : b) c = 'a' + rng() % 3; ok &= Solution().validSubstringCount(a,b) == brute(a,b); }
    puts(ok ? "OK 3297" : "FAIL 3297");
}
