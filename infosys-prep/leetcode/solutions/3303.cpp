// LC 3303 Find the Occurrence of First Almost Equal Substring
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> zfunc(const string& t) {
        int n = t.size(); vector<int> z(n, 0); z[0] = n;
        for (int i = 1, l = 0, r = 0; i < n; i++) {
            if (i < r) z[i] = min(r - i, z[i - l]);
            while (i + z[i] < n && t[z[i]] == t[i + z[i]]) z[i]++;
            if (i + z[i] > r) { l = i; r = i + z[i]; }
        }
        return z;
    }
public:
    int minStartingIndex(string s, string pattern) {
        int n = s.size(), m = pattern.size();
        // pre[i] = how many letters of pattern match s starting at i (from the front)
        vector<int> z1 = zfunc(pattern + "#" + s);
        // suf: same on reversed strings = matching letters counted from the back
        string rs(s.rbegin(), s.rend()), rp(pattern.rbegin(), pattern.rend());
        vector<int> z2 = zfunc(rp + "#" + rs);
        for (int i = 0; i + m <= n; i++) {
            int pre = z1[m + 1 + i];
            int end = i + m - 1;                       // last index of the window in s
            int suf = z2[m + 1 + (n - 1 - end)];
            if (pre + suf >= m - 1) return i;          // at most one mismatched position in between
        }
        return -1;
    }
};
// ---- tests ----
int brute(string& s, string& p) {
    int n = s.size(), m = p.size();
    for (int i = 0; i + m <= n; i++) { int d = 0; for (int j = 0; j < m; j++) d += s[i + j] != p[j]; if (d <= 1) return i; }
    return -1;
}
int main() {
    bool ok = true;
    ok &= Solution().minStartingIndex("abcdefg", "bcdffg") == 1;
    ok &= Solution().minStartingIndex("ababbababa", "bacaba") == 4;
    ok &= Solution().minStartingIndex("abcd", "dba") == -1;
    ok &= Solution().minStartingIndex("dde", "d") == 0;
    if (!ok) cout << "FAIL 3303 examples\n";
    mt19937 rng(3303);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 12, m = 1 + rng() % (n - 1); string s, p;
        for (int i = 0; i < n; i++) s += char('a' + rng() % 3);
        for (int i = 0; i < m; i++) p += char('a' + rng() % 3);
        if (Solution().minStartingIndex(s, p) != brute(s, p)) { ok = false; cout << "FAIL 3303 brute\n"; }
    }
    cout << (ok ? "OK 3303" : "FAIL 3303") << "\n";
}
