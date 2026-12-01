// LC 1397 Find All Good Strings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findGoodStrings(int n, string s1, string s2, string evil) {
        const int MOD = 1e9 + 7;
        int m = evil.size();
        // KMP automaton: go[j][c] = matched length after reading c with j chars of evil matched
        vector<int> f(m, 0);
        for (int i = 1, k = 0; i < m; i++) { while (k && evil[i] != evil[k]) k = f[k - 1]; if (evil[i] == evil[k]) k++; f[i] = k; }
        vector<array<int,26>> go(m);
        for (int j = 0; j < m; j++) for (int c = 0; c < 26; c++) {
            if (evil[j] - 'a' == c) go[j][c] = j + 1;
            else go[j][c] = j ? go[f[j - 1]][c] : 0;
        }
        // dp[j][lo][hi]: ways so far with match state j, still equal to s1 prefix (lo), to s2 prefix (hi)
        vector<array<array<int,2>,2>> dp(m), nd(m);
        for (auto& a : dp) for (auto& b : a) b.fill(0);
        dp[0][1][1] = 1;
        for (int pos = 0; pos < n; pos++) {
            for (auto& a : nd) for (auto& b : a) b.fill(0);
            for (int j = 0; j < m; j++) for (int lo = 0; lo < 2; lo++) for (int hi = 0; hi < 2; hi++) {
                int cur = dp[j][lo][hi];
                if (!cur) continue;
                int from = lo ? s1[pos] - 'a' : 0, to = hi ? s2[pos] - 'a' : 25;
                for (int c = from; c <= to; c++) {
                    int nj = go[j][c];
                    if (nj == m) continue;                    // evil completed: not allowed
                    int nlo = lo && c == from, nhi = hi && c == to;
                    nd[nj][nlo][nhi] = (nd[nj][nlo][nhi] + cur) % MOD;
                }
            }
            swap(dp, nd);
        }
        long long ans = 0;
        for (int j = 0; j < m; j++) for (int a = 0; a < 2; a++) for (int b = 0; b < 2; b++) ans += dp[j][a][b];
        return (int)(ans % MOD);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().findGoodStrings(2, "aa", "da", "b") == 51;
    ok &= Solution().findGoodStrings(8, "leetcode", "leetgoes", "leet") == 0;
    ok &= Solution().findGoodStrings(2, "gx", "gz", "x") == 2;
    mt19937 rng(1397);
    for (int it = 0; it < 200 && ok; it++) {
        int n = 1 + rng() % 3; string a, b, e;
        for (int i = 0; i < n; i++) a += char('a' + rng() % 26), b += char('a' + rng() % 26);
        if (a > b) swap(a, b);
        int el = 1 + rng() % 3; for (int i = 0; i < el; i++) e += char('a' + rng() % 3);
        if (rng() % 2) { a[0] = 'a'; b[0] = 'c'; }
        long long cnt = 0; string s(n, 'a');
        function<void(int)> gen = [&](int p) {
            if (p == n) { if (s >= a && s <= b && s.find(e) == string::npos) cnt++; return; }
            for (char c = 'a'; c <= 'z'; c++) { s[p] = c; gen(p + 1); }
        };
        gen(0);
        if (Solution().findGoodStrings(n, a, b, e) != cnt) { ok = false; cout << "FAIL 1397 brute\n"; }
    }
    cout << (ok ? "OK 1397" : "FAIL 1397") << "\n";
}
