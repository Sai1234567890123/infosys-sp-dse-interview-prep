// LC 2516 Take K of Each Character From Left and Right
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int takeCharacters(string s, int k) {
        int n = s.size(), total[3] = {0};
        for (char c : s) total[c - 'a']++;
        for (int i = 0; i < 3; i++) if (total[i] < k) return -1;
        // the characters NOT taken form one middle window; make it as long as possible
        // while every letter outside it still appears at least k times
        int inWin[3] = {0}, best = 0, l = 0;
        for (int r = 0; r < n; r++) {
            inWin[s[r] - 'a']++;
            while (total[s[r] - 'a'] - inWin[s[r] - 'a'] < k)   // too few of s[r] left outside
                inWin[s[l++] - 'a']--;
            best = max(best, r - l + 1);
        }
        return n - best;
    }
};
// ---- tests ----
int brute(string s, int k) {
    int n = s.size(), best = INT_MAX;
    for (int i = 0; i <= n; i++) for (int j = 0; i + j <= n; j++) {   // i from the left, j from the right
        int c[3] = {0}; for (int t = 0; t < i; t++) c[s[t] - 'a']++; for (int t = n - j; t < n; t++) c[s[t] - 'a']++;
        if (c[0] >= k && c[1] >= k && c[2] >= k) best = min(best, i + j); }
    return best == INT_MAX ? -1 : best;
}
int main() {
    bool ok = true;
    { Solution s; if (s.takeCharacters("aabaaaacaabc", 2) != 8) { ok = false; cout << "FAIL 2516 ex1\n"; } }
    { Solution s; if (s.takeCharacters("a", 1) != -1) { ok = false; cout << "FAIL 2516 ex2\n"; } }
    mt19937 rng(2516);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 12 + 1; string a; for (int i = 0; i < n; i++) a += char('a' + rng() % 3);
        int k = rng() % 4;
        Solution s; if (s.takeCharacters(a, k) != brute(a, k)) { ok = false; cout << "FAIL 2516 brute\n"; }
    }
    if (ok) cout << "OK 2516\n";
}
