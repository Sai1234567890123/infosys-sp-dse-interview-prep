// LC 1432 Max Difference You Can Get From Changing an Integer
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // replace every occurrence of digit x in s by digit y
    string rep(string s, char x, char y) {
        for (char &c : s) if (c == x) c = y;
        return s;
    }
public:
    int maxDiff(int num) {
        string s = to_string(num);
        // largest: turn the first digit that is not 9 into 9
        string a = s;
        for (char c : s) if (c != '9') { a = rep(s, c, '9'); break; }
        // smallest: first digit -> 1 if it is not 1, else first later digit not in {0,1} -> 0
        string b = s;
        if (s[0] != '1') b = rep(s, s[0], '1');
        else for (size_t i = 1; i < s.size(); i++)
            if (s[i] != '0' && s[i] != '1') { b = rep(s, s[i], '0'); break; }
        return stoi(a) - stoi(b);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int n, int exp) { int r = Solution().maxDiff(n); if (r != exp) { ok = false; printf("FAIL 1432 %d got %d exp %d\n", n, r, exp); } };
    chk(555, 888); chk(9, 8);
    mt19937 rng(4);
    for (int t = 0; t < 400; t++) {
        int n = (t < 200) ? t + 1 : rng() % 100000000 + 1;
        string s = to_string(n); int mx = INT_MIN, mn = INT_MAX;
        for (char x = '0'; x <= '9'; x++) for (char y = '0'; y <= '9'; y++) {
            string u = s; for (char &c : u) if (c == x) c = y;
            if (u[0] == '0') continue;               // no leading zero and value not 0
            int v = stoi(u); mx = max(mx, v); mn = min(mn, v);
        }
        chk(n, mx - mn);
    }
    if (ok) puts("OK 1432");
}
