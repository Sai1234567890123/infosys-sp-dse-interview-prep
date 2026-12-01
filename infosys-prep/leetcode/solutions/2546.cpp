// LC 2546 Apply Bitwise Operations to Make Strings Equal
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool makeStringsEqual(string s, string target) {
        // A 1 can create or destroy any other bit, but the last 1 can never vanish
        // and 1s never appear from all zeros. So only "contains a 1" matters.
        bool s1 = s.find('1') != string::npos;
        bool t1 = target.find('1') != string::npos;
        return s1 == t1;
    }
};
// ---- tests ----
bool brute(string s, string t) {
    set<string> seen{s}; queue<string> q; q.push(s);
    while (!q.empty()) {
        string c = q.front(); q.pop(); if (c == t) return true;
        for (int i = 0; i < (int)c.size(); i++) for (int j = 0; j < (int)c.size(); j++) if (i != j) {
            string x = c; int a = c[i] - '0', b = c[j] - '0';
            x[i] = char('0' + (a | b)); x[j] = char('0' + (a ^ b));
            if (seen.insert(x).second) q.push(x);
        }
    }
    return false;
}
int main() {
    bool ok = true;
    if (Solution().makeStringsEqual("1010", "0110") != true) { ok = false; cout << "FAIL 2546 ex1\n"; }
    if (Solution().makeStringsEqual("11", "00") != false) { ok = false; cout << "FAIL 2546 ex2\n"; }
    mt19937 rng(2);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 5 + 2; string s(n, '0'), u(n, '0');
        for (int i = 0; i < n; i++) { if (rng() % 3 == 0) s[i] = '1'; if (rng() % 3 == 0) u[i] = '1'; }
        if (Solution().makeStringsEqual(s, u) != brute(s, u)) { ok = false; cout << "FAIL 2546 brute " << s << " " << u << "\n"; break; }
    }
    if (ok) cout << "OK 2546\n";
}
