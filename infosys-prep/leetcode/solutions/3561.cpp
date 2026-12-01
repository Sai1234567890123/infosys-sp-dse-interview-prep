// LC 3561 Resulting String After Adjacent Removals
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string resultingString(string s) {
        string st;   // the string built so far acts as a stack
        for (char c : s) {
            int d = st.empty() ? 0 : abs(st.back() - c);
            if (!st.empty() && (d == 1 || d == 25)) st.pop_back();  // consecutive letters (a/z wrap) cancel
            else st.push_back(c);
        }
        return st;
    }
};
// ---- tests ----
string brute(string s) {
    while (true) {
        bool ch = false;
        for (size_t i = 0; i + 1 < s.size(); i++) { int d = abs(s[i] - s[i + 1]); if (d == 1 || d == 25) { s.erase(i, 2); ch = true; break; } }
        if (!ch) return s;
    }
}
int main() {
    bool ok = true;
    if (Solution().resultingString("abc") != "c") { ok = false; cout << "FAIL 3561 ex1\n"; }
    if (Solution().resultingString("adcb") != "") { ok = false; cout << "FAIL 3561 ex2\n"; }
    if (Solution().resultingString("zadb") != "db") { ok = false; cout << "FAIL 3561 ex3\n"; }
    mt19937 rng(26);
    for (int t = 0; t < 1000 && ok; t++) {
        int n = rng() % 12 + 1; string s; const char* al = "abcxyz";
        for (int i = 0; i < n; i++) s += al[rng() % 6];
        if (brute(s) != Solution().resultingString(s)) { ok = false; cout << "FAIL 3561 brute " << s << "\n"; }
    }
    if (ok) cout << "OK 3561\n";
}
