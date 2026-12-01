// LC 2430 Maximum Deletions on a String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int deleteString(string s) {
        int n = s.size();
        vector<int> dp(n + 1, 0);              // dp[i] = max operations to delete suffix s[i..]
        vector<int> nxt(n + 2, 0), cur(n + 2, 0);  // lcp rows: nxt = lcp(i+1, *), cur = lcp(i, *)
        for (int i = n - 1; i >= 0; i--) {
            for (int j = n - 1; j > i; j--) cur[j] = s[i] == s[j] ? nxt[j + 1] + 1 : 0;   // lcp of suffixes i and j
            dp[i] = 1;                          // delete everything at once
            for (int len = 1; i + 2 * len <= n; len++)
                if (cur[i + len] >= len)        // first len letters equal the next len letters
                    dp[i] = max(dp[i], dp[i + len] + 1);
            swap(cur, nxt);
        }
        return dp[0];
    }
};
// ---- tests ----
map<string,int> memo;
int brute(const string& s) {
    if (s.empty()) return 0;
    if (memo.count(s)) return memo[s];
    int r = 1;
    for (int l = 1; 2 * l <= (int)s.size(); l++) if (s.compare(0, l, s, l, l) == 0) r = max(r, 1 + brute(s.substr(l)));
    return memo[s] = r;
}
int main() {
    bool ok = true;
    ok &= Solution().deleteString("abcabcdabc") == 2;
    ok &= Solution().deleteString("aaabaab") == 4;
    ok &= Solution().deleteString("aaaaa") == 5;
    if (!ok) cout << "FAIL 2430 examples\n";
    mt19937 rng(2430);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 2);
        if (Solution().deleteString(s) != brute(s)) { ok = false; cout << "FAIL 2430 brute " << s << "\n"; }
    }
    cout << (ok ? "OK 2430" : "FAIL 2430") << "\n";
}
