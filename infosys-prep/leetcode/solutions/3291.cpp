// LC 3291 Minimum Number of Valid Strings to Form Target I
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> zfunc(const string& s) {           // z[i] = longest common prefix of s and s[i..]
        int n = s.size(); vector<int> z(n, 0);
        for (int i = 1, l = 0, r = 0; i < n; i++) {
            if (i < r) z[i] = min(r - i, z[i - l]);
            while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
            if (i + z[i] > r) { l = i; r = i + z[i]; }
        }
        return z;
    }
public:
    int minValidStrings(vector<string>& words, string target) {
        int n = target.size();
        vector<int> reach(n, 0);                   // reach[i] = longest word prefix matching target at i
        for (auto &w : words) {
            vector<int> z = zfunc(w + "#" + target);
            int off = w.size() + 1;
            for (int i = 0; i < n; i++) reach[i] = max(reach[i], z[off + i]);
        }
        // any shorter prefix is valid too, so from i we can jump to any of i+1 .. i+reach[i]
        int jumps = 0, curEnd = 0, farthest = 0;  // classic jump game II
        for (int i = 0; i < n; i++) {
            farthest = max(farthest, i + reach[i]);
            if (i == curEnd) {                     // must take another piece starting in [.., curEnd]
                if (farthest <= i) return -1;      // stuck
                jumps++;
                curEnd = farthest;
                if (curEnd >= n) break;
            }
        }
        return jumps;
    }
};
// ---- tests ----
int brute(vector<string> words, string t) {
    set<string> pre; for (auto &w : words) for (size_t l = 1; l <= w.size(); l++) pre.insert(w.substr(0, l));
    int n = t.size(); vector<int> dp(n + 1, INT_MAX); dp[0] = 0;
    for (int i = 0; i < n; i++) if (dp[i] != INT_MAX)
        for (int j = i + 1; j <= n; j++) if (pre.count(t.substr(i, j - i))) dp[j] = min(dp[j], dp[i] + 1);
    return dp[n] == INT_MAX ? -1 : dp[n];
}
int main() {
    bool ok = true;
    { vector<string> w{"abc","aaaaa","bcdef"}; if (Solution().minValidStrings(w, "aabcdabc") != 3) ok = false; }
    { vector<string> w{"abababab","ab"}; if (Solution().minValidStrings(w, "ababaababa") != 2) ok = false; }
    { vector<string> w{"abcdef"}; if (Solution().minValidStrings(w, "xyz") != -1) ok = false; }
    mt19937 rng(37);
    auto rs = [&](int len) { string s; for (int i = 0; i < len; i++) s += char('a' + rng() % 3); return s; };
    for (int it = 0; it < 400 && ok; it++) {
        int k = 1 + rng() % 4; vector<string> w(k); for (auto &x : w) x = rs(1 + rng() % 5);
        string t = rs(1 + rng() % 12);
        int e = brute(w, t), r = Solution().minValidStrings(w, t);
        if (e != r) { ok = false; cout << "mismatch " << t << " " << r << " " << e << "\n"; }
    }
    cout << (ok ? "OK 3291" : "FAIL 3291") << "\n";
}
