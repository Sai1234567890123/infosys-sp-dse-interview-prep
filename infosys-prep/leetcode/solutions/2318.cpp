// LC 2318 Number of Distinct Roll Sequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int distinctSequences(int n) {
        const int MOD = 1e9 + 7;
        if (n == 1) return 6;
        // dp[a][b] = number of valid sequences whose last two rolls are a, b (1..6)
        vector<vector<long long>> dp(7, vector<long long>(7, 0));
        for (int a = 1; a <= 6; a++)
            for (int b = 1; b <= 6; b++)
                if (a != b && gcd(a, b) == 1) dp[a][b] = 1;
        for (int len = 3; len <= n; len++) {
            vector<vector<long long>> nd(7, vector<long long>(7, 0));
            for (int a = 1; a <= 6; a++)
                for (int b = 1; b <= 6; b++) {
                    if (!dp[a][b]) continue;
                    for (int c = 1; c <= 6; c++)
                        // c must be coprime with b, differ from b (gcd covers it) and from a (gap 2)
                        if (c != a && c != b && gcd(b, c) == 1)
                            nd[b][c] = (nd[b][c] + dp[a][b]) % MOD;
                }
            dp = nd;
        }
        long long total = 0;
        for (int a = 1; a <= 6; a++) for (int b = 1; b <= 6; b++) total += dp[a][b];
        return (int)(total % MOD);
    }
};
// ---- tests ----
int brute(int n) {   // enumerate all 6^n sequences
    int cnt = 0; vector<int> s(n, 1);
    while (true) {
        bool f = true;
        for (int i = 0; i + 1 < n; i++) if (gcd(s[i], s[i+1]) != 1) f = false;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n && j - i <= 2; j++) if (s[i] == s[j]) f = false;
        cnt += f;
        int p = 0; while (p < n && s[p] == 6) s[p++] = 1;
        if (p == n) break;
        s[p]++;
    }
    return cnt;
}
int main() {
    bool ok = true;
    { Solution s; if (s.distinctSequences(4) != 184) { ok = false; cout << "FAIL 2318 ex1\n"; } }
    { Solution s; if (s.distinctSequences(2) != 22) { ok = false; cout << "FAIL 2318 ex2\n"; } }
    for (int n = 1; n <= 7 && ok; n++) { Solution s; if (s.distinctSequences(n) != brute(n)) { ok = false; cout << "FAIL 2318 brute n=" << n << "\n"; } }
    { Solution s; int v = s.distinctSequences(10000); if (v < 0) { ok = false; cout << "FAIL 2318 big\n"; } }
    if (ok) cout << "OK 2318\n";
}
