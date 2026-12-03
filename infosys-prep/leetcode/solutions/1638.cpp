// LC 1638 Count Substrings That Differ by One Character
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countSubstrings(string s, string t) {
        int m = s.size(), n = t.size(), ans = 0;
        // for every pair of positions with s[i] != t[j] (the single mismatch),
        // L = equal chars extending left, R = equal chars extending right; it is in (L+1)*(R+1) pairs
        vector<vector<int>> L(m + 1, vector<int>(n + 1, 0)), R(m + 2, vector<int>(n + 2, 0));
        for (int i = 1; i <= m; i++)
            for (int j = 1; j <= n; j++)
                L[i][j] = s[i - 1] == t[j - 1] ? L[i - 1][j - 1] + 1 : 0;   // common suffix ending at i-1, j-1
        for (int i = m; i >= 1; i--)
            for (int j = n; j >= 1; j--)
                R[i][j] = s[i - 1] == t[j - 1] ? R[i + 1][j + 1] + 1 : 0;   // common prefix starting at i-1, j-1
        for (int i = 1; i <= m; i++)
            for (int j = 1; j <= n; j++)
                if (s[i - 1] != t[j - 1])
                    ans += (L[i - 1][j - 1] + 1) * (R[i + 1][j + 1] + 1);
        return ans;
    }
};
// ---- tests ----
int brute(const string& s, const string& t) {
    int c = 0;
    for (size_t i = 0; i < s.size(); i++) for (size_t j = 0; j < t.size(); j++)
        for (size_t len = 1; i + len <= s.size() && j + len <= t.size(); len++) { int d = 0; for (size_t x = 0; x < len; x++) d += s[i + x] != t[j + x]; if (d == 1) c++; }
    return c;
}
int main() {
    bool ok = true;
    if (Solution().countSubstrings("aba", "baba") != 6) { ok = false; cout << "FAIL 1638 ex1\n"; }
    if (Solution().countSubstrings("ab", "bb") != 3) { ok = false; cout << "FAIL 1638 ex2\n"; }
    mt19937 rng(22);
    for (int it = 0; it < 400 && ok; it++) {
        string s, t; int a = rng() % 8 + 1, b = rng() % 8 + 1;
        for (int i = 0; i < a; i++) s += char('a' + rng() % 2);
        for (int i = 0; i < b; i++) t += char('a' + rng() % 2);
        if (Solution().countSubstrings(s, t) != brute(s, t)) { ok = false; cout << "FAIL 1638 brute\n"; }
    }
    if (ok) cout << "OK 1638\n";
}
