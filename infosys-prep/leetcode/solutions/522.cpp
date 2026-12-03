// LC 522 Longest Uncommon Subsequence II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    bool isSub(const string& a, const string& b) {   // is a a subsequence of b?
        size_t i = 0;
        for (char c : b) if (i < a.size() && a[i] == c) i++;
        return i == a.size();
    }
public:
    int findLUSlength(vector<string>& strs) {
        int n = strs.size(), best = -1;
        for (int i = 0; i < n; i++) {
            // if any subsequence of strs[i] is uncommon, the whole strs[i] is too (and longer)
            bool uncommon = true;
            for (int j = 0; j < n && uncommon; j++)
                if (i != j && isSub(strs[i], strs[j])) uncommon = false;
            if (uncommon) best = max(best, (int)strs[i].size());
        }
        return best;
    }
};
// ---- tests ----
bool sub(const string& a, const string& b) { size_t i = 0; for (char c : b) if (i < a.size() && a[i] == c) i++; return i == a.size(); }
int brute(vector<string>& s) {   // enumerate every subsequence of every string
    int best = -1, n = s.size();
    for (int i = 0; i < n; i++) for (int m = 1; m < (1 << s[i].size()); m++) {
        string t; for (size_t b = 0; b < s[i].size(); b++) if (m >> b & 1) t += s[i][b];
        int cnt = 0; for (int j = 0; j < n; j++) cnt += sub(t, s[j]);
        if (cnt == 1) best = max(best, (int)t.size());
    }
    return best;
}
int main() {
    bool ok = true;
    { Solution s; vector<string> a = {"aba","cdc","eae"}; if (s.findLUSlength(a) != 3) { ok = false; cout << "FAIL 522 ex1\n"; } }
    { Solution s; vector<string> a = {"aaa","aaa","aa"}; if (s.findLUSlength(a) != -1) { ok = false; cout << "FAIL 522 ex2\n"; } }
    mt19937 rng(522);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 4 + 2; vector<string> a(n);
        for (auto& x : a) { int l = rng() % 5 + 1; for (int i = 0; i < l; i++) x += char('a' + rng() % 2); }
        Solution s; if (s.findLUSlength(a) != brute(a)) { ok = false; cout << "FAIL 522 brute\n"; }
    }
    if (ok) cout << "OK 522\n";
}
