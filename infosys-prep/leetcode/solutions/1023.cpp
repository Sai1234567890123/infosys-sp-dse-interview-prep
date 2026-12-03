// LC 1023 Camelcase Matching
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<bool> camelMatch(vector<string>& queries, string pattern) {
        vector<bool> ans;
        for (const string &q : queries) {
            size_t j = 0; bool good = true;
            for (char c : q) {
                if (j < pattern.size() && c == pattern[j]) j++;   // match next pattern char greedily
                else if (isupper(c)) { good = false; break; }     // an extra uppercase can't be inserted
            }
            ans.push_back(good && j == pattern.size());          // whole pattern must be used
        }
        return ans;
    }
};
// ---- tests ----
bool brute(const string &q, const string &p) {   // DP: can p + inserted lowercase letters equal q?
    int n = q.size(), m = p.size();
    vector<vector<bool>> dp(n + 1, vector<bool>(m + 1, false)); dp[0][0] = true;
    for (int i = 1; i <= n; i++) for (int j = 0; j <= m; j++) {
        if (islower(q[i-1]) && dp[i-1][j]) dp[i][j] = true;
        if (j > 0 && q[i-1] == p[j-1] && dp[i-1][j-1]) dp[i][j] = true;
    }
    return dp[n][m];
}
int main() {
    bool ok = true;
    vector<string> qs{"FooBar","FooBarTest","FootBall","FrameBuffer","ForceFeedBack"};
    ok &= Solution().camelMatch(qs, "FB") == vector<bool>{true,false,true,true,false};
    ok &= Solution().camelMatch(qs, "FoBa") == vector<bool>{true,false,true,false,false};
    ok &= Solution().camelMatch(qs, "FoBaT") == vector<bool>{false,true,false,false,false};
    mt19937 rng(1023);
    const string al = "abAB";
    for (int it = 0; it < 500 && ok; it++) {
        vector<string> q(3); for (auto &s : q) { int n = 1 + rng() % 7; for (int i = 0; i < n; i++) s += al[rng() % 4]; }
        string p; int m = 1 + rng() % 4; for (int i = 0; i < m; i++) p += al[rng() % 4];
        auto got = Solution().camelMatch(q, p);
        for (int i = 0; i < 3; i++) if (got[i] != brute(q[i], p)) { ok = false; cout << "FAIL 1023 brute\n"; }
    }
    cout << (ok ? "OK 1023" : "FAIL 1023") << "\n";
}
