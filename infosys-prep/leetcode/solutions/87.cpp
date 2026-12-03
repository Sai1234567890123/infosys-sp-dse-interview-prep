// LC 87 Scramble String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isScramble(string s1, string s2) {
        int n = s1.size();
        // dp[len][i][j]: is s2.substr(j, len) a scramble of s1.substr(i, len)?
        vector<vector<vector<char>>> dp(n + 1, vector<vector<char>>(n, vector<char>(n, 0)));
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) dp[1][i][j] = s1[i] == s2[j];
        for (int len = 2; len <= n; len++)
            for (int i = 0; i + len <= n; i++)
                for (int j = 0; j + len <= n; j++)
                    for (int a = 1; a < len && !dp[len][i][j]; a++) {   // left part has length a
                        if (dp[a][i][j] && dp[len - a][i + a][j + a]) dp[len][i][j] = 1;          // no swap
                        else if (dp[a][i][j + len - a] && dp[len - a][i + a][j]) dp[len][i][j] = 1; // swapped
                    }
        return dp[n][0][0];
    }
};
// ---- tests ----
set<string> allScr(const string& s) {   // every string the scramble process can produce
    if (s.size() == 1) return {s};
    set<string> res;
    for (size_t a = 1; a < s.size(); a++) {
        auto L = allScr(s.substr(0, a)), R = allScr(s.substr(a));
        for (auto& x : L) for (auto& y : R) { res.insert(x + y); res.insert(y + x); }
    }
    return res;
}
int main() {
    Solution sol; bool ok = true;
    ok &= sol.isScramble("great", "rgeat") == true;
    ok &= sol.isScramble("abcde", "caebd") == false;
    ok &= sol.isScramble("a", "a") == true;
    mt19937 rng(87);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 6 + 1; string s; for (int i = 0; i < n; i++) s += 'a' + rng() % 3;
        string u = s; shuffle(u.begin(), u.end(), rng);
        auto S = allScr(s);
        if (sol.isScramble(s, u) != (S.count(u) > 0)) ok = false;
    }
    puts(ok ? "OK 87" : "FAIL 87");
}
