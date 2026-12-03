// LC 2565 Subsequence With the Minimum Score
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumScore(string s, string t) {
        int n = s.size(), m = t.size();
        // suf[j] = start index in s when t[j..m-1] is matched as late as possible (-1 = impossible)
        vector<int> suf(m + 1, -1);
        suf[m] = n;                                      // empty suffix needs nothing
        for (int j = m - 1, p = n - 1; j >= 0; j--) {
            while (p >= 0 && s[p] != t[j]) p--;
            if (p < 0) break;
            suf[j] = p--;
        }
        int ans = m;                                     // removing all of t always works
        int pos = 0;                                     // s[0..pos-1] used by the kept prefix t[0..i-1]
        int j = 0;
        for (int i = 0; i <= m; i++) {
            if (i > 0) {                                 // extend the prefix greedily (earliest match)
                while (pos < n && s[pos] != t[i - 1]) pos++;
                if (pos == n) break;                     // prefix t[0..i-1] cannot be matched
                pos++;
            }
            j = max(j, i);
            while (suf[j] < pos) j++;                    // first suffix that fits after the prefix
            ans = min(ans, j - i);                       // remove t[i..j-1]: score j - i
        }
        return ans;
    }
};
// ---- tests ----
bool isSub(const string& a, const string& s) { size_t p = 0; for (char c : s) if (p < a.size() && a[p] == c) p++; return p == a.size(); }
int brute(const string& s, const string& t) {
    if (isSub(t, s)) return 0;
    int m = t.size(), best = m;
    for (int l = 0; l < m; l++) for (int r = l; r < m; r++) if (isSub(t.substr(0, l) + t.substr(r + 1), s)) best = min(best, r - l + 1);
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().minimumScore("abacaba", "bzaa") == 1;
    ok &= Solution().minimumScore("cde", "xyz") == 3;
    mt19937 rng(17);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 9, m = 1 + rng() % 9, A = 1 + rng() % 3;
        string s(n, 'a'), t(m, 'a'); for (auto& c : s) c = 'a' + rng() % A; for (auto& c : t) c = 'a' + rng() % A;
        if (Solution().minimumScore(s, t) != brute(s, t)) { ok = false; cout << s << " " << t << "\n"; }
    }
    cout << (ok ? "OK 2565" : "FAIL 2565") << "\n";
}
