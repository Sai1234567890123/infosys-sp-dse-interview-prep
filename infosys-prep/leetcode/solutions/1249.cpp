// LC 1249 Minimum Remove to Make Valid Parentheses
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string minRemoveToMakeValid(string s) {
        vector<int> open;                       // indices of '(' not yet matched
        vector<bool> del(s.size(), false);
        for (int i = 0; i < (int)s.size(); i++) {
            if (s[i] == '(') open.push_back(i);
            else if (s[i] == ')') {
                if (open.empty()) del[i] = true;  // ')' with nothing to close: must go
                else open.pop_back();             // match with the nearest '('
            }
        }
        for (int i : open) del[i] = true;         // leftover '(' never got closed
        string res;
        for (int i = 0; i < (int)s.size(); i++) if (!del[i]) res += s[i];
        return res;
    }
};
// ---- tests ----
bool validParens(const string& t) { int b = 0; for (char c : t) { if (c == '(') b++; else if (c == ')') { if (--b < 0) return false; } } return b == 0; }
bool isSubseq(const string& t, const string& s) { size_t j = 0; for (char c : s) if (j < t.size() && t[j] == c) j++; return j == t.size(); }
int bestLen(const string& s) {
    int n = s.size(), best = 0;
    for (int m = 0; m < (1 << n); m++) { string t; for (int i = 0; i < n; i++) if (m >> i & 1) t += s[i]; if (validParens(t)) best = max(best, (int)t.size()); }
    return best;
}
bool check(const string& s, const string& r) { return validParens(r) && isSubseq(r, s) && (int)r.size() == bestLen(s); }
int main() {
    bool ok = true;
    for (string s : {"lee(t(c)o)de)", "a)b(c)d", "))(("}) ok &= check(s, Solution().minRemoveToMakeValid(s));
    ok &= Solution().minRemoveToMakeValid("))((") == "";
    mt19937 rng(11);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; string s; for (int i = 0; i < n; i++) { int r = rng() % 3; s += r == 0 ? '(' : r == 1 ? ')' : 'a'; }
        if (!check(s, Solution().minRemoveToMakeValid(s))) { ok = false; cout << "mismatch " << s << "\n"; }
    }
    cout << (ok ? "OK 1249" : "FAIL 1249") << "\n";
}
