// LC 1312 Minimum Insertion Steps to Make a String Palindrome
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minInsertions(string s) {
        // characters in the longest palindromic subsequence (LPS) stay; each other one needs a mirror copy
        // LPS(s) = LCS(s, reverse(s))
        string r(s.rbegin(), s.rend());
        int n = s.size();
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                dp[i][j] = (s[i-1] == r[j-1]) ? dp[i-1][j-1] + 1 : max(dp[i-1][j], dp[i][j-1]);
        return n - dp[n][n];
    }
};
// ---- tests ----
int brute(const string& s) {   // n - longest palindromic subsequence, by trying every subsequence
    int n = s.size(), best = 0;
    for (int m = 1; m < (1 << n); m++) { string t; for (int i = 0; i < n; i++) if (m >> i & 1) t += s[i]; if (t == string(t.rbegin(), t.rend())) best = max(best, (int)t.size()); }
    return n - best;
}
int main() {
    bool ok = true;
    vector<pair<string,int>> ex = {{"zzazz",0},{"mbadm",2},{"leetcode",5}};
    for (auto& [s, e] : ex) if (Solution().minInsertions(s) != e) { ok = false; printf("FAIL 1312 example\n"); }
    mt19937 rng(26);
    for (int it = 0; it < 300; it++) {
        string s(rng()%12+1, 'a'); for (auto& c : s) c = 'a'+rng()%3;
        if (Solution().minInsertions(s) != brute(s)) { ok = false; printf("FAIL 1312 brute\n"); break; }
    }
    if (ok) printf("OK 1312\n");
}
