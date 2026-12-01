// LC 132 Palindrome Partitioning II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minCut(string s) {
        int n = s.size();
        vector<int> cut(n + 1);                     // cut[i] = min cuts for the first i chars
        for (int i = 0; i <= n; i++) cut[i] = i - 1; // worst case: every char alone (cut[0] = -1)
        for (int c = 0; c < n; c++) {
            // expand palindromes around centre c (odd) and c,c+1 (even)
            for (int l = c, r = c; l >= 0 && r < n && s[l] == s[r]; l--, r++)
                cut[r + 1] = min(cut[r + 1], cut[l] + 1);
            for (int l = c, r = c + 1; l >= 0 && r < n && s[l] == s[r]; l--, r++)
                cut[r + 1] = min(cut[r + 1], cut[l] + 1);
        }
        return cut[n];
    }
};
// ---- tests ----
int brute(const string& s) {
    int n = s.size(); vector<int> d(n + 1, INT_MAX); d[0] = -1;
    for (int i = 1; i <= n; i++) for (int j = 0; j < i; j++) { string t = s.substr(j, i - j);
        if (t == string(t.rbegin(), t.rend())) d[i] = min(d[i], d[j] + 1); }
    return d[n];
}
int main() {
    bool ok = true;
    vector<string> in = {"aab","a","ab"}; vector<int> out = {1,0,1};
    for (int i = 0; i < 3; i++) if (Solution().minCut(in[i]) != out[i]) { ok = false; cout << "FAIL 132 ex" << i + 1 << "\n"; }
    mt19937 rng(19);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 12 + 1; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 3);
        if (Solution().minCut(s) != brute(s)) { ok = false; cout << "FAIL 132 brute\n"; }
    }
    if (ok) cout << "OK 132\n";
}
