// LC 1278 Palindrome Partitioning III
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int palindromePartition(string s, int k) {
        int n = s.size();
        // cost[i][j] = changes needed to make s[i..j] a palindrome
        vector<vector<int>> cost(n, vector<int>(n, 0));
        for (int len = 2; len <= n; len++)
            for (int i = 0; i + len - 1 < n; i++) {
                int j = i + len - 1;
                cost[i][j] = (len > 2 ? cost[i + 1][j - 1] : 0) + (s[i] != s[j]);
            }
        const int INF = 1e9;
        // dp[p][i] = min changes to split the first i chars into p palindromes
        vector<vector<int>> dp(k + 1, vector<int>(n + 1, INF));
        dp[0][0] = 0;
        for (int p = 1; p <= k; p++)
            for (int i = p; i <= n; i++)
                for (int j = p - 1; j < i; j++)          // last piece is s[j..i-1]
                    if (dp[p - 1][j] < INF) dp[p][i] = min(dp[p][i], dp[p - 1][j] + cost[j][i - 1]);
        return dp[k][n];
    }
};
// ---- tests ----
int bruteRec(const string& s, int pos, int k) {
    int n = s.size();
    if (k == 0) return pos == n ? 0 : 1e9;
    int best = 1e9;
    for (int e = pos + 1; e <= n; e++) { int c = 0; for (int a = pos, b = e - 1; a < b; a++, b--) c += s[a] != s[b];
        best = min(best, c + bruteRec(s, e, k - 1)); }
    return best;
}
int main() {
    bool ok = true;
    if (Solution().palindromePartition("abc", 2) != 1) { ok = false; cout << "FAIL 1278 ex1\n"; }
    if (Solution().palindromePartition("aabbc", 3) != 0) { ok = false; cout << "FAIL 1278 ex2\n"; }
    if (Solution().palindromePartition("leetcode", 8) != 0) { ok = false; cout << "FAIL 1278 ex3\n"; }
    mt19937 rng(10);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 8 + 1, k = rng() % n + 1; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 3);
        if (Solution().palindromePartition(s, k) != bruteRec(s, 0, k)) { ok = false; cout << "FAIL 1278 brute\n"; }
    }
    if (ok) cout << "OK 1278\n";
}
