// LC 1931 Painting a Grid With Three Different Colors
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int colorTheGrid(int m, int n) {
        const int MOD = 1e9 + 7;
        // 1. list every valid column (m cells, adjacent cells differ), stored as base-3 digits
        vector<vector<int>> cols;
        vector<int> cur(m);
        function<void(int)> gen = [&](int i) {
            if (i == m) { cols.push_back(cur); return; }
            for (int c = 0; c < 3; c++) if (i == 0 || cur[i - 1] != c) { cur[i] = c; gen(i + 1); }
        };
        gen(0);
        int S = cols.size();                       // at most 3 * 2^(m-1) = 48
        // 2. two columns can sit side by side if no row has the same color in both
        vector<vector<int>> nxt(S);
        for (int a = 0; a < S; a++) for (int b = 0; b < S; b++) {
            bool okp = true;
            for (int i = 0; i < m; i++) if (cols[a][i] == cols[b][i]) { okp = false; break; }
            if (okp) nxt[a].push_back(b);
        }
        // 3. dp over columns: dp[s] = ways to paint columns so far with the last column = s
        vector<long long> dp(S, 1);
        for (int j = 1; j < n; j++) {
            vector<long long> nd(S, 0);
            for (int a = 0; a < S; a++) if (dp[a]) for (int b : nxt[a]) nd[b] = (nd[b] + dp[a]) % MOD;
            dp = nd;
        }
        long long ans = 0;
        for (long long v : dp) ans = (ans + v) % MOD;
        return (int)ans;
    }
};
// ---- tests ----
long long brute(int m, int n) {
    int cells = m * n; long long total = 1; for (int i = 0; i < cells; i++) total *= 3;
    long long cnt = 0;
    for (long long code = 0; code < total; code++) {
        vector<int> g(cells); long long c = code; for (int i = 0; i < cells; i++) { g[i] = c % 3; c /= 3; }
        bool okp = true;
        for (int r = 0; r < m && okp; r++) for (int col = 0; col < n && okp; col++) {
            if (r + 1 < m && g[r * n + col] == g[(r + 1) * n + col]) okp = false;
            if (col + 1 < n && g[r * n + col] == g[r * n + col + 1]) okp = false;
        }
        cnt += okp;
    }
    return cnt;
}
int main() {
    bool ok = true;
    ok &= Solution().colorTheGrid(1, 1) == 3;
    ok &= Solution().colorTheGrid(1, 2) == 6;
    ok &= Solution().colorTheGrid(5, 5) == 580986;
    if (!ok) cout << "FAIL 1931 example\n";
    for (int m = 1; m <= 5 && ok; m++) for (int n = 1; m * n <= 10 && ok; n++)
        if (Solution().colorTheGrid(m, n) != brute(m, n)) { ok = false; cout << "FAIL 1931 brute " << m << " " << n << "\n"; }
    if (ok) cout << "OK 1931\n";
}
