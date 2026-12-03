// LC 838 Push Dominoes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string pushDominoes(string dominoes) {
        // add virtual walls: an 'L' before the start and an 'R' after the end change nothing
        string s = "L" + dominoes + "R";
        int n = s.size();
        for (int i = 0, j = 1; j < n; j++) {
            if (s[j] == '.') continue;
            // s[i] and s[j] are consecutive pushed dominoes with only '.' between them
            if (s[i] == s[j]) {                        // L..L or R..R: everything falls the same way
                for (int k = i + 1; k < j; k++) s[k] = s[i];
            } else if (s[i] == 'R' && s[j] == 'L') {   // R...L: fall towards the middle, middle stays if odd
                for (int l = i + 1, r = j - 1; l < r; l++, r--) { s[l] = 'R'; s[r] = 'L'; }
            }                                          // L...R: nothing pushes the dots, they stay upright
            i = j;
        }
        return s.substr(1, n - 2);
    }
};
// ---- tests ----
string brute(string s) {   // simulate second by second
    int n = s.size();
    while (true) {
        string t = s;
        for (int i = 0; i < n; i++) if (s[i] == '.') {
            bool fromL = i > 0 && s[i - 1] == 'R', fromR = i + 1 < n && s[i + 1] == 'L';
            if (fromL && !fromR) t[i] = 'R'; else if (fromR && !fromL) t[i] = 'L';
        }
        if (t == s) return s;
        s = t;
    }
}
int main() {
    bool ok = true;
    auto chk = [&](string s, string exp) { string r = Solution().pushDominoes(s); if (r != exp) { ok = false; cout << s << " got " << r << " exp " << exp << "\n"; } };
    chk("RR.L", "RR.L");
    chk(".L.R...LR..L..", "LL.RR.LLRRLL..");
    mt19937 rng(167);
    const string al = "LR....";
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 14; string s; for (int i = 0; i < n; i++) s += al[rng() % al.size()];
        chk(s, brute(s));
    }
    cout << (ok ? "OK 838" : "FAIL 838") << "\n";
}
