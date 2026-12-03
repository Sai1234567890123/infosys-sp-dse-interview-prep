// LC 2434 Using a Robot to Print the Lexicographically Smallest String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string robotWithString(string s) {
        int n = s.size();
        vector<char> sufMin(n + 1, 'z' + 1);           // smallest letter still left in s[i..]
        for (int i = n - 1; i >= 0; i--) sufMin[i] = min(s[i], sufMin[i + 1]);
        string t, p;                                   // t is used as a stack
        for (int i = 0; i < n; i++) {
            t.push_back(s[i]);                         // operation 1: move s[i] onto t
            // write t's top while nothing smaller is still waiting in s
            while (!t.empty() && t.back() <= sufMin[i + 1]) { p.push_back(t.back()); t.pop_back(); }
        }
        return p;                                      // t is empty here (sufMin[n] is above 'z')
    }
};
// ---- tests ----
void all(const string& s, size_t i, string t, string p, string& best) {
    if (i == s.size() && t.empty()) { best = min(best, p); return; }
    if (i < s.size()) all(s, i + 1, t + s[i], p, best);
    if (!t.empty()) { char c = t.back(); t.pop_back(); all(s, i, t, p + c, best); }
}
int main() {
    bool ok = true;
    ok &= Solution().robotWithString("zza") == "azz";
    ok &= Solution().robotWithString("bac") == "abc";
    ok &= Solution().robotWithString("bdda") == "addb";
    mt19937 rng(53);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 8; string s(n, 'a'); for (auto& c : s) c = 'a' + rng() % 3;
        string best(1, '{'); all(s, 0, "", "", best);
        if (Solution().robotWithString(s) != best) { ok = false; cout << "mismatch " << s << "\n"; }
    }
    cout << (ok ? "OK 2434" : "FAIL 2434") << "\n";
}
