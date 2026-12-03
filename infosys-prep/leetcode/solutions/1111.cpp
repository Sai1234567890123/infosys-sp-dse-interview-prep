// LC 1111 Maximum Nesting Depth of Two Valid Parentheses Strings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> maxDepthAfterSplit(string seq) {
        vector<int> ans(seq.size());
        int depth = 0;
        for (int i = 0; i < (int)seq.size(); i++) {
            if (seq[i] == '(') {
                depth++;
                ans[i] = depth % 2;   // odd levels -> B, even levels -> A
            } else {
                ans[i] = depth % 2;   // a ')' closes the '(' at the same level, same side
                depth--;
            }
        }
        return ans;
    }
};
// ---- tests ----
int depthOf(const string& t) { int b = 0, m = 0; for (char c : t) { b += c == '(' ? 1 : -1; if (b < 0) return -1; m = max(m, b); } return b == 0 ? m : -1; }
int splitScore(const string& s, const vector<int>& a) {
    if (a.size() != s.size()) return -1;
    string A, B; for (size_t i = 0; i < s.size(); i++) { if (a[i] == 0) A += s[i]; else if (a[i] == 1) B += s[i]; else return -1; }
    int da = depthOf(A), db = depthOf(B); if (da < 0 || db < 0) return -1; return max(da, db);
}
int bruteBest(const string& s) {
    int n = s.size(), best = INT_MAX;
    for (int m = 0; m < (1 << n); m++) { vector<int> a(n); for (int i = 0; i < n; i++) a[i] = m >> i & 1; int sc = splitScore(s, a); if (sc >= 0) best = min(best, sc); }
    return best;
}
string randVPS(mt19937& rng, int pairs) { string s; int open = 0, left = pairs; while (left || open) { if (left && (open == 0 || rng() % 2)) { s += '('; open++; left--; } else { s += ')'; open--; } } return s; }
int main() {
    bool ok = true;
    for (string s : {"(()())", "()(())()"}) ok &= splitScore(s, Solution().maxDepthAfterSplit(s)) == bruteBest(s);
    mt19937 rng(9);
    for (int it = 0; it < 300 && ok; it++) {
        string s = randVPS(rng, 1 + rng() % 7);
        if (splitScore(s, Solution().maxDepthAfterSplit(s)) != bruteBest(s)) { ok = false; cout << "mismatch " << s << "\n"; }
    }
    cout << (ok ? "OK 1111" : "FAIL 1111") << "\n";
}
