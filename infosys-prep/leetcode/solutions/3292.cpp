// LC 3292 Minimum Number of Valid Strings to Form Target II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minValidStrings(vector<string>& words, string target) {
        int n = target.size();
        // reach[i] = longest prefix of some word that matches target starting at i.
        // Any shorter prefix is valid too, so from i we may jump to any i+1 .. i+reach[i].
        vector<int> reach(n, 0);
        for (auto &w : words) {
            string s = w + '#' + target;                     // Z-function: match length of w at each target position
            int L = s.size(), m = w.size(); vector<int> z(L, 0);
            for (int i = 1, l = 0, r = 0; i < L; i++) {
                if (i < r) z[i] = min(r - i, z[i - l]);
                while (i + z[i] < L && s[z[i]] == s[i + z[i]]) z[i]++;
                if (i + z[i] > r) { l = i; r = i + z[i]; }
            }
            for (int i = 0; i < n; i++) reach[i] = max(reach[i], z[m + 1 + i]);
        }
        // Jump Game II: minimum jumps from 0 to n.
        int jumps = 0, curEnd = 0, farthest = 0;
        for (int i = 0; i < n; i++) {
            farthest = max(farthest, i + reach[i]);
            if (i == curEnd) {                                // must take another piece to go past curEnd
                if (farthest <= i) return -1;                 // stuck: nothing starts here
                jumps++; curEnd = farthest;
                if (curEnd >= n) return jumps;
            }
        }
        return curEnd >= n ? jumps : -1;
    }
};
// ---- tests ----
int brute(vector<string>& words, string t) {
    set<string> pre; for (auto &w : words) for (size_t l = 1; l <= w.size(); l++) pre.insert(w.substr(0, l));
    int n = t.size(); vector<int> dp(n + 1, INT_MAX); dp[0] = 0;
    for (int i = 0; i < n; i++) if (dp[i] != INT_MAX) for (int l = 1; i + l <= n; l++) if (pre.count(t.substr(i, l))) dp[i + l] = min(dp[i + l], dp[i] + 1);
    return dp[n] == INT_MAX ? -1 : dp[n];
}
int main() {
    bool ok = true;
    { vector<string> w{"abc","aaaaa","bcdef"}; ok &= Solution().minValidStrings(w, "aabcdabc") == 3; }
    { vector<string> w{"abababab","ab"}; ok &= Solution().minValidStrings(w, "ababaababa") == 2; }
    { vector<string> w{"abcdef"}; ok &= Solution().minValidStrings(w, "xyz") == -1; }
    mt19937 rng(26);
    for (int it = 0; it < 500 && ok; it++) {
        int k = 1 + rng() % 3; vector<string> w(k); for (auto &x : w) { int l = 1 + rng() % 5; for (int i = 0; i < l; i++) x += char('a' + rng() % 3); }
        int n = 1 + rng() % 10; string t; for (int i = 0; i < n; i++) t += char('a' + rng() % 3);
        if (Solution().minValidStrings(w, t) != brute(w, t)) { ok = false; cout << t << "\n"; }
    }
    cout << (ok ? "OK 3292" : "FAIL 3292") << "\n";
}
