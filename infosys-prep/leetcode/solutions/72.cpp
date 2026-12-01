// LC 72 Edit Distance
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minDistance(string word1, string word2) {
        int n = word1.size(), m = word2.size();
        // dp[i][j] = edits to turn word1[0..i) into word2[0..j)
        vector<vector<int>> dp(n + 1, vector<int>(m + 1));
        for (int i = 0; i <= n; i++) dp[i][0] = i;   // delete everything
        for (int j = 0; j <= m; j++) dp[0][j] = j;   // insert everything
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++) {
                if (word1[i-1] == word2[j-1]) dp[i][j] = dp[i-1][j-1];   // match, no cost
                else dp[i][j] = 1 + min({dp[i-1][j-1],    // replace
                                         dp[i-1][j],      // delete from word1
                                         dp[i][j-1]});    // insert into word1
            }
        return dp[n][m];
    }
};
// ---- tests ----
int brute(const string& a, const string& b, int i, int j) {
    if (i == (int)a.size()) return b.size() - j;
    if (j == (int)b.size()) return a.size() - i;
    if (a[i] == b[j]) return brute(a, b, i+1, j+1);
    return 1 + min({brute(a, b, i+1, j+1), brute(a, b, i+1, j), brute(a, b, i, j+1)});
}
int main() {
    bool ok = true;
    if (Solution().minDistance("horse", "ros") != 3) { ok = false; printf("FAIL 72 ex1\n"); }
    if (Solution().minDistance("intention", "execution") != 5) { ok = false; printf("FAIL 72 ex2\n"); }
    if (Solution().minDistance("", "abc") != 3) { ok = false; printf("FAIL 72 empty\n"); }
    mt19937 rng(14);
    for (int it = 0; it < 300; it++) {
        string a(rng()%7, 'a'), b(rng()%7, 'a'); for (auto& c : a) c = 'a' + rng()%3; for (auto& c : b) c = 'a' + rng()%3;
        if (Solution().minDistance(a, b) != brute(a, b, 0, 0)) { ok = false; printf("FAIL 72 brute\n"); break; }
    }
    if (ok) printf("OK 72\n");
}
