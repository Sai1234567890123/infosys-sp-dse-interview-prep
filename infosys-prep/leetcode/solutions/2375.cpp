// LC 2375 Construct Smallest Number From DI String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string smallestNumber(string pattern) {
        string res, st;
        int n = pattern.size();
        for (int i = 0; i <= n; i++) {
            st.push_back('1' + i);                  // next smallest unused digit
            if (i == n || pattern[i] == 'I') {      // a run of D's ends: output it reversed
                while (!st.empty()) { res.push_back(st.back()); st.pop_back(); }
            }
        }
        return res;
    }
};
// ---- tests ----
string brute(const string& p) {   // digits 1..9 distinct, try strings in increasing order
    int n = p.size() + 1; string cur; vector<bool> used(10); string ans;
    function<bool()> go = [&]() {
        if ((int)cur.size() == n) { ans = cur; return true; }
        for (char d = '1'; d <= '9'; d++) {
            if (used[d - '0']) continue;
            int k = cur.size();
            if (k > 0 && ((p[k-1] == 'I') != (cur[k-1] < d))) continue;
            used[d - '0'] = true; cur.push_back(d);
            if (go()) return true;
            cur.pop_back(); used[d - '0'] = false;
        }
        return false;
    };
    go(); return ans;
}
int main() {
    Solution sol; bool ok = true;
    ok &= sol.smallestNumber("IIIDIDDD") == "123549876";
    ok &= sol.smallestNumber("DDD") == "4321";
    for (int len = 1; len <= 8 && ok; len++)
        for (int m = 0; m < (1 << len); m++) {
            string p; for (int i = 0; i < len; i++) p += (m >> i & 1) ? 'D' : 'I';
            if (sol.smallestNumber(p) != brute(p)) { ok = false; break; }
        }
    puts(ok ? "OK 2375" : "FAIL 2375");
}
