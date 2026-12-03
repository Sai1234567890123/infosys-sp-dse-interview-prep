// LC 3325 Count Substrings With K-Frequency Characters I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfSubstrings(string s, int k) {
        int n = s.size(), l = 0, res = 0;
        int cnt[26] = {0};
        for (int r = 0; r < n; r++) {
            cnt[s[r] - 'a']++;
            // window [l, r] is valid: every extension [l, r..n-1] is valid too
            while (cnt[s[r] - 'a'] >= k) {
                res += n - r;
                cnt[s[l] - 'a']--;
                l++;
            }
        }
        return res;
    }
};
// ---- tests ----
int brute(const string& s, int k) {
    int n = s.size(), r = 0;
    for (int i = 0; i < n; i++) { int c[26] = {0}; bool good = false; for (int j = i; j < n; j++) { if (++c[s[j] - 'a'] >= k) good = true; r += good; } }
    return r;
}
int main() {
    Solution sol; bool ok = true;
    ok &= sol.numberOfSubstrings("abacb", 2) == 4;
    ok &= sol.numberOfSubstrings("abcde", 1) == 15;
    mt19937 rng(53);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 15 + 1, k = rng() % n + 1; string s(n, 'a'); for (char& c : s) c = 'a' + rng() % 3;
        if (sol.numberOfSubstrings(s, k) != brute(s, k)) ok = false;
    }
    puts(ok ? "OK 3325" : "FAIL 3325");
}
