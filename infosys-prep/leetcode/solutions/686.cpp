// LC 686 Repeated String Match
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int repeatedStringMatch(string a, string b) {
        // build the KMP failure table of b
        int m = b.size();
        vector<int> fail(m, 0);
        for (int i = 1, k = 0; i < m; i++) {
            while (k && b[i] != b[k]) k = fail[k - 1];
            if (b[i] == b[k]) k++;
            fail[i] = k;
        }
        // any match starts inside the first copy of a, so scanning
        // a repeated until length |a| + |b| (plus one copy) is enough
        int na = a.size(), limit = m / na + 2;
        long long len = (long long)limit * na;
        for (long long i = 0, k = 0; i < len; i++) {
            char c = a[i % na];
            while (k && c != b[k]) k = fail[k - 1];
            if (c == b[k]) k++;
            if (k == m) return (int)(i / na) + 1;       // match ends in copy number i/na
        }
        return -1;
    }
};
// ---- tests ----
int brute(string a, string b) {
    string s;
    for (int k = 1; k <= (int)b.size() / (int)a.size() + 3; k++) { s += a; if (s.find(b) != string::npos) return k; }
    return -1;
}
int main() {
    Solution sol; bool ok = true;
    ok &= sol.repeatedStringMatch("abcd", "cdabcdab") == 3;
    ok &= sol.repeatedStringMatch("a", "aa") == 2;
    ok &= sol.repeatedStringMatch("abc", "wxyz") == -1;
    mt19937 rng(686);
    for (int t = 0; t < 500 && ok; t++) {
        int na = rng() % 4 + 1, nb = rng() % 10 + 1; string a, b;
        for (int i = 0; i < na; i++) a += 'a' + rng() % 2;
        if (rng() % 2) { string s; while ((int)s.size() < nb + na * 2) s += a; int st = rng() % na; b = s.substr(st, nb); }
        else for (int i = 0; i < nb; i++) b += 'a' + rng() % 2;
        if (sol.repeatedStringMatch(a, b) != brute(a, b)) { ok = false; cout << "FAIL 686 " << a << " " << b << "\n"; }
    }
    puts(ok ? "OK 686" : "FAIL 686");
}
