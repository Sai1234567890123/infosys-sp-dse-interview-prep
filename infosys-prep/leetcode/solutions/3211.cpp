// LC 3211 Generate Binary Strings Without Adjacent Zeros
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> res;
    void build(string& cur, int n) {
        if ((int)cur.size() == n) { res.push_back(cur); return; }
        cur.push_back('1'); build(cur, n); cur.pop_back();   // '1' is always allowed
        if (cur.empty() || cur.back() == '1') {               // '0' only if previous is not '0'
            cur.push_back('0'); build(cur, n); cur.pop_back();
        }
    }
    vector<string> validStrings(int n) {
        res.clear();
        string cur;
        build(cur, n);
        return res;
    }
};
// ---- tests ----
vector<string> brute(int n) {
    vector<string> r;
    for (int m = 0; m < (1 << n); m++) { string s; for (int i = n - 1; i >= 0; i--) s += char('0' + (m >> i & 1));
        if (s.find("00") == string::npos) r.push_back(s); }
    return r;
}
int main() {
    bool ok = true;
    for (int n = 1; n <= 12; n++) {           // includes both examples (n=3, n=1); any order accepted
        auto a = Solution().validStrings(n), b = brute(n); sort(a.begin(), a.end());
        if (a != b) { ok = false; cout << "FAIL 3211 n=" << n << "\n"; }
    }
    auto e1 = Solution().validStrings(3); sort(e1.begin(), e1.end());
    if (e1 != vector<string>{"010","011","101","110","111"}) { ok = false; cout << "FAIL 3211 ex1\n"; }
    auto e2 = Solution().validStrings(1); sort(e2.begin(), e2.end());
    if (e2 != vector<string>{"0","1"}) { ok = false; cout << "FAIL 3211 ex2\n"; }
    if (ok) cout << "OK 3211\n";
}
