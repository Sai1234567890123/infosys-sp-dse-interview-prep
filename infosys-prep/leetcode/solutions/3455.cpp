// LC 3455 Shortest Matching Substring
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // all start positions where pat occurs in s (KMP); empty pat matches at every 0..n
    vector<int> occ(const string& s, const string& pat) {
        int n = s.size(), m = pat.size();
        vector<int> res;
        if (m == 0) { for (int i = 0; i <= n; i++) res.push_back(i); return res; }
        vector<int> f(m, 0);
        for (int i = 1, k = 0; i < m; i++) {
            while (k && pat[i] != pat[k]) k = f[k - 1];
            if (pat[i] == pat[k]) k++;
            f[i] = k;
        }
        for (int i = 0, k = 0; i < n; i++) {
            while (k && s[i] != pat[k]) k = f[k - 1];
            if (s[i] == pat[k]) k++;
            if (k == m) { res.push_back(i - m + 1); k = f[k - 1]; }
        }
        return res;
    }
public:
    int shortestMatchingSubstring(string s, string p) {
        int s1 = p.find('*'), s2 = p.find('*', s1 + 1);
        string a = p.substr(0, s1), b = p.substr(s1 + 1, s2 - s1 - 1), c = p.substr(s2 + 1);
        vector<int> A = occ(s, a), B = occ(s, b), C = occ(s, c);
        int la = a.size(), lb = b.size(), lc = c.size();
        int ans = INT_MAX, ia = 0, ic = 0;
        for (int j : B) {                       // b starts at j, scanned left to right
            // latest a whose end <= j
            while (ia < (int)A.size() && A[ia] + la <= j) ia++;
            if (ia == 0) continue;
            int i = A[ia - 1];
            // earliest c starting at >= j + lb
            while (ic < (int)C.size() && C[ic] < j + lb) ic++;
            if (ic == (int)C.size()) break;
            ans = min(ans, C[ic] + lc - i);
        }
        return ans == INT_MAX ? -1 : ans;
    }
};
// ---- tests ----
int brute(const string& s, const string& p) {
    int s1 = p.find('*'), s2 = p.find('*', s1 + 1);
    string a = p.substr(0, s1), b = p.substr(s1 + 1, s2 - s1 - 1), c = p.substr(s2 + 1);
    int n = s.size(), best = INT_MAX;
    for (int i = 0; i <= n; i++) for (int L = 0; i + L <= n; L++) {
        if (L < (int)(a.size() + b.size() + c.size())) continue;
        string t = s.substr(i, L);
        if (t.compare(0, a.size(), a) != 0) continue;
        if (t.compare(L - c.size(), c.size(), c) != 0) continue;
        string mid = t.substr(a.size(), L - a.size() - c.size());
        if (mid.find(b) == string::npos) continue;
        best = min(best, L);
    }
    return best == INT_MAX ? -1 : best;
}
int main() {
    bool ok = true;
    ok &= Solution().shortestMatchingSubstring("abaacbaecebce", "ba*c*ce") == 8;
    ok &= Solution().shortestMatchingSubstring("baccbaadbc", "cc*baa*adb") == -1;
    ok &= Solution().shortestMatchingSubstring("a", "**") == 0;
    ok &= Solution().shortestMatchingSubstring("madlogic", "*adlogi*") == 6;
    mt19937 rng(3455);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 2);
        auto rs = [&]() { int m = rng() % 3; string t; for (int i = 0; i < m; i++) t += char('a' + rng() % 2); return t; };
        string p = rs() + "*" + rs() + "*" + rs();
        if (Solution().shortestMatchingSubstring(s, p) != brute(s, p)) { ok = false; cout << "FAIL 3455 " << s << " " << p << "\n"; }
    }
    cout << (ok ? "OK 3455" : "FAIL 3455") << "\n";
}
