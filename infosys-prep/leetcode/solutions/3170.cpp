// LC 3170 Lexicographically Minimum String After Removing Stars
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string clearStars(string s) {
        vector<vector<int>> pos(26);          // indices of each letter still present, in increasing order
        vector<bool> removed(s.size(), false);
        for (int i = 0; i < (int)s.size(); i++) {
            if (s[i] != '*') { pos[s[i] - 'a'].push_back(i); continue; }
            removed[i] = true;
            for (int c = 0; c < 26; c++)      // smallest letter to the left must go
                if (!pos[c].empty()) {
                    // delete its RIGHTMOST copy: keeps the earlier copies, which keeps the string smaller
                    removed[pos[c].back()] = true;
                    pos[c].pop_back();
                    break;
                }
        }
        string out;
        for (int i = 0; i < (int)s.size(); i++) if (!removed[i]) out += s[i];
        return out;
    }
};
// ---- tests ----
string best;
void rec(string s) {   // s uses '#' for deleted chars; try every allowed choice
    size_t st = s.find('*');
    if (st == string::npos) { string t; for (char c : s) if (c != '#') t += c; if (best.empty() || t < best) best = t; return; }
    char mn = 'z' + 1; for (size_t i = 0; i < st; i++) if (s[i] != '#') mn = min(mn, s[i]);
    for (size_t i = 0; i < st; i++) if (s[i] == mn) { string t = s; t[i] = '#'; t[st] = '#'; rec(t); }
}
int main() {
    bool ok = true;
    auto chk = [&](string s, string exp) { string r = Solution().clearStars(s); if (r != exp) { ok = false; cout << s << " got " << r << " exp " << exp << "\n"; } };
    chk("aaba*", "aab");
    chk("abc", "abc");
    mt19937 rng(71);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; string s; int letters = 0;
        for (int i = 0; i < n; i++) { if (letters > 0 && rng() % 3 == 0) { s += '*'; letters--; } else { s += char('a' + rng() % 3); letters++; } }
        best = ""; rec(s);
        string exp = best;
        chk(s, exp);
    }
    cout << (ok ? "OK 3170" : "FAIL 3170") << "\n";
}
