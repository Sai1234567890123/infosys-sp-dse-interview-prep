// LC 2116 Check if a Parentheses String Can Be Valid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canBeValid(string s, string locked) {
        int n = s.size();
        if (n % 2) return false;                 // odd length can never balance
        // left to right: every prefix needs enough '(' (locked '(' or free chars) to cover locked ')'
        int bal = 0;
        for (int i = 0; i < n; i++) {
            bal += (s[i] == '(' || locked[i] == '0') ? 1 : -1;
            if (bal < 0) return false;
        }
        // right to left: every suffix needs enough ')' (locked ')' or free) to cover locked '('
        bal = 0;
        for (int i = n - 1; i >= 0; i--) {
            bal += (s[i] == ')' || locked[i] == '0') ? 1 : -1;
            if (bal < 0) return false;
        }
        return true;
    }
};
// ---- tests ----
bool brute(string s, string lk) {   // try every assignment of the free positions
    int n = s.size(); vector<int> fr; for (int i = 0; i < n; i++) if (lk[i] == '0') fr.push_back(i);
    for (int m = 0; m < (1 << fr.size()); m++) {
        string t = s; for (size_t j = 0; j < fr.size(); j++) t[fr[j]] = (m >> j & 1) ? '(' : ')';
        int b = 0; bool f = true; for (char c : t) { b += c == '(' ? 1 : -1; if (b < 0) f = false; }
        if (f && b == 0) return true;
    }
    return false;
}
int main() {
    bool ok = true;
    vector<tuple<string, string, bool>> ex = {{"))()))", "010100", true}, {"()()", "0000", true}, {")", "0", false}, {"(((())(((())", "111111010111", true}};
    for (auto& [a, b, e] : ex) { Solution s; if (s.canBeValid(a, b) != e) { ok = false; cout << "FAIL 2116 example\n"; } }
    mt19937 rng(2116);
    for (int it = 0; it < 1000 && ok; it++) {
        int n = rng() % 12 + 1; string a, b;
        for (int i = 0; i < n; i++) { a += rng() % 2 ? '(' : ')'; b += rng() % 2 ? '1' : '0'; }
        Solution s; if (s.canBeValid(a, b) != brute(a, b)) { ok = false; cout << "FAIL 2116 brute\n"; }
    }
    if (ok) cout << "OK 2116\n";
}
