// LC 3228 Maximum Number of Operations to Move Ones to the End
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxOperations(string s) {
        int n = s.size(), ones = 0, ops = 0;
        for (int i = 0; i < n; i++) {
            if (s[i] == '1') ones++;
            // a block of zeros ends here: every 1 to its left must jump over it once
            else if (i + 1 == n || s[i + 1] == '1') ops += ones;
        }
        return ops;
    }
};
// ---- tests ----
map<string, int> memo;
int brute(const string& s) {   // try every legal operation
    auto it = memo.find(s); if (it != memo.end()) return it->second;
    int n = s.size(), b = 0;
    for (int i = 0; i + 1 < n; i++) if (s[i] == '1' && s[i + 1] == '0') {
        string t = s; int j = i + 1; while (j + 1 < n && t[j + 1] == '0') j++;
        t[i] = '0'; t[j] = '1'; b = max(b, 1 + brute(t));
    }
    return memo[s] = b;
}
int main() {
    bool ok = true;
    auto chk = [&](string s, int exp) { int r = Solution().maxOperations(s); if (r != exp) { ok = false; printf("FAIL 3228 %s got %d exp %d\n", s.c_str(), r, exp); } };
    chk("1001101", 4); chk("00111", 0);
    mt19937 rng(20);
    for (int t = 0; t < 400; t++) { int n = rng() % 12 + 1; string s; for (int i = 0; i < n; i++) s += char('0' + rng() % 2); chk(s, brute(s)); }
    if (ok) puts("OK 3228");
}
