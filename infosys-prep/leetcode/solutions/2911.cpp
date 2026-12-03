// LC 2911 Minimum Changes to Make K Semi-palindromes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumChanges(string s, int k) {
        int n = s.size();
        const int INF = 1e9;
        // cost[i][j] = min changes to make s[i..j] a semi-palindrome
        vector<vector<int>> cost(n, vector<int>(n, INF));
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                int len = j - i + 1;
                for (int d = 1; d < len; d++) {
                    if (len % d) continue;
                    int c = 0, groups = len / d;
                    // for each residue r, the chars s[i+r], s[i+r+d], ... must form a palindrome
                    for (int r = 0; r < d; r++)
                        for (int a = 0, b = groups - 1; a < b; a++, b--)
                            c += s[i + r + a * d] != s[i + r + b * d];
                    cost[i][j] = min(cost[i][j], c);
                }
            }
        // dp[p][i] = min changes to split s[0..i-1] into p semi-palindromes
        vector<vector<int>> dp(k + 1, vector<int>(n + 1, INF));
        dp[0][0] = 0;
        for (int p = 1; p <= k; p++)
            for (int i = 2; i <= n; i++)
                for (int j = 0; j + 2 <= i; j++)            // last piece s[j..i-1], length >= 2
                    if (dp[p - 1][j] < INF)
                        dp[p][i] = min(dp[p][i], dp[p - 1][j] + cost[j][i - 1]);
        return dp[k][n];
    }
};
// ---- tests ----
bool semi(const string& t) {
    int len = t.size();
    for (int d = 1; d < len; d++) if (len % d == 0) {
        bool g = true;
        for (int r = 0; r < d && g; r++) { string x; for (int p = r; p < len; p += d) x += t[p]; if (!equal(x.begin(), x.end(), x.rbegin())) g = false; }
        if (g) return true;
    }
    return false;
}
int pieceBrute(const string& t) {   // try every string over a..c of the same length
    int len = t.size(), tot = 1, best = INT_MAX; for (int i = 0; i < len; i++) tot *= 3;
    for (int c = 0; c < tot; c++) { string u(len, 'a'); int x = c, diff = 0; for (int i = 0; i < len; i++) { u[i] = 'a' + x % 3; x /= 3; diff += u[i] != t[i]; } if (diff < best && semi(u)) best = diff; }
    return best;
}
int brute(const string& s, int k) {
    int n = s.size(), best = INT_MAX;
    for (int mask = 0; mask < (1 << (n - 1)); mask++) {
        if (__builtin_popcount(mask) != k - 1) continue;
        int start = 0, tot = 0; bool g = true;
        for (int i = 0; i < n && g; i++) if (i == n - 1 || (mask >> i & 1)) { int c = pieceBrute(s.substr(start, i - start + 1)); if (c == INT_MAX) g = false; else tot += c; start = i + 1; }
        if (g) best = min(best, tot);
    }
    return best;
}
int main() {
    bool ok = true;
    vector<string> in = {"abcac","abcdef","aabbaa"}; vector<int> ks = {2,2,3}, out = {1,2,0};
    for (int i = 0; i < 3; i++) if (Solution().minimumChanges(in[i], ks[i]) != out[i]) { ok = false; cout << "FAIL 2911 ex" << i + 1 << "\n"; }
    mt19937 rng(2911);
    for (int it = 0; it < 200 && ok; it++) {
        int n = rng() % 7 + 2, k = rng() % (n / 2) + 1; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 3);
        if (Solution().minimumChanges(s, k) != brute(s, k)) { ok = false; cout << "FAIL 2911 brute " << s << " " << k << "\n"; }
    }
    if (ok) cout << "OK 2911\n";
}
