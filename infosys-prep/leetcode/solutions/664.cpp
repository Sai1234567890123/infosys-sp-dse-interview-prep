// LC 664 Strange Printer
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int strangePrinter(string s) {
        int n = s.size();
        // dp[i][j] = fewest turns to print s[i..j]
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
        for (int i = n - 1; i >= 0; i--) {
            dp[i][i] = 1;
            for (int j = i + 1; j < n; j++) {
                dp[i][j] = dp[i][j - 1] + 1;                 // print s[j] on its own
                for (int k = i; k < j; k++)                  // or extend the turn that printed s[k] == s[j]
                    if (s[k] == s[j])
                        dp[i][j] = min(dp[i][j], dp[i][k] + (k + 1 <= j - 1 ? dp[k + 1][j - 1] : 0));
            }
        }
        return dp[0][n - 1];
    }
};
// ---- tests ----
int brute(const string& s) {   // BFS over printer states ('.' = empty)
    int n = s.size(); string chars; for (char c : s) if (chars.find(c) == string::npos) chars += c;
    map<string,int> d; queue<string> q; string st(n, '.'); d[st] = 0; q.push(st);
    while (!q.empty()) { string u = q.front(); q.pop(); if (u == s) return d[u];
        for (int l = 0; l < n; l++) for (int r = l; r < n; r++) for (char c : chars) {
            string v = u; for (int i = l; i <= r; i++) v[i] = c; if (!d.count(v)) { d[v] = d[u] + 1; q.push(v); } } }
    return -1;
}
int main() {
    Solution sol; bool ok = true;
    ok &= sol.strangePrinter("aaabbb") == 2;
    ok &= sol.strangePrinter("aba") == 2;
    mt19937 rng(664);
    for (int t = 0; t < 200 && ok; t++) {
        int n = rng() % 6 + 1; string s; for (int i = 0; i < n; i++) s += 'a' + rng() % 3;
        if (sol.strangePrinter(s) != brute(s)) { ok = false; cout << s << "\n"; }
    }
    puts(ok ? "OK 664" : "FAIL 664");
}
