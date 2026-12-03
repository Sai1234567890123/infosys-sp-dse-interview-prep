// LC 2209 Minimum White Tiles After Covering With Carpets
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumWhiteTiles(string floor, int numCarpets, int carpetLen) {
        int n = floor.size();
        // dp[j][i] = fewest visible white tiles among the first i tiles using at most j carpets
        vector<vector<int>> dp(numCarpets + 1, vector<int>(n + 1, 0));
        for (int i = 1; i <= n; i++) dp[0][i] = dp[0][i - 1] + (floor[i - 1] == '1');
        for (int j = 1; j <= numCarpets; j++)
            for (int i = 1; i <= n; i++)
                dp[j][i] = min(dp[j][i - 1] + (floor[i - 1] == '1'),     // tile i-1 left uncovered
                               dp[j - 1][max(0, i - carpetLen)]);          // a carpet ends at tile i-1
        return dp[numCarpets][n];
    }
};
// ---- tests ----
int brute(string f, int c, int L) {
    int n = f.size(), best = INT_MAX;
    // try every multiset of carpet start positions (c small)
    vector<int> pos(c, 0);
    function<void(int,int)> go = [&](int idx, int from) {
        if (idx == c) {
            vector<bool> cov(n, false);
            for (int p : pos) for (int t = p; t < min(n, p + L); t++) cov[t] = true;
            int w = 0; for (int t = 0; t < n; t++) w += f[t] == '1' && !cov[t];
            best = min(best, w); return;
        }
        for (int p = from; p < n; p++) { pos[idx] = p; go(idx + 1, p); }
    };
    go(0, 0);
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().minimumWhiteTiles("10110101", 2, 2) == 2;
    ok &= Solution().minimumWhiteTiles("11111", 2, 3) == 0;
    if (!ok) cout << "FAIL 2209 examples\n";
    mt19937 rng(2209);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 9, c = 1 + rng() % 3, L = 1 + rng() % n; string f;
        for (int i = 0; i < n; i++) f += char('0' + rng() % 2);
        if (Solution().minimumWhiteTiles(f, c, L) != brute(f, c, L)) { ok = false; cout << "FAIL 2209 brute\n"; }
    }
    cout << (ok ? "OK 2209" : "FAIL 2209") << "\n";
}
