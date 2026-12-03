// LC 828 Count Unique Characters of All Substrings of a Given String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int uniqueLetterString(string s) {
        int n = s.size();
        vector<int> prv(n), nxt(n), last(26, -1);
        for (int i = 0; i < n; i++) { prv[i] = last[s[i] - 'A']; last[s[i] - 'A'] = i; }   // previous same letter
        fill(last.begin(), last.end(), n);
        for (int i = n - 1; i >= 0; i--) { nxt[i] = last[s[i] - 'A']; last[s[i] - 'A'] = i; } // next same letter
        long long total = 0;
        // s[i] is unique in [l..r] iff prv[i] < l <= i <= r < nxt[i]
        for (int i = 0; i < n; i++) total += (long long)(i - prv[i]) * (nxt[i] - i);
        return (int)total;
    }
};
// ---- tests ----
int brute(const string& s) {
    int n = s.size(), t = 0;
    for (int l = 0; l < n; l++) for (int r = l; r < n; r++) { int cnt[26] = {}; for (int i = l; i <= r; i++) cnt[s[i] - 'A']++; for (int c = 0; c < 26; c++) t += cnt[c] == 1; }
    return t;
}
int main() {
    bool ok = true;
    ok &= Solution().uniqueLetterString("ABC") == 10;
    ok &= Solution().uniqueLetterString("ABA") == 8;
    ok &= Solution().uniqueLetterString("LEETCODE") == 92;
    mt19937 rng(131);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 15; string s; for (int i = 0; i < n; i++) s += char('A' + rng() % 4);
        if (Solution().uniqueLetterString(s) != brute(s)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 828" : "FAIL 828") << "\n";
}
