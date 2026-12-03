// LC 1140 Stone Game II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int stoneGameII(vector<int>& piles) {
        int n = piles.size();
        vector<int> suf(n + 1, 0);
        for (int i = n - 1; i >= 0; i--) suf[i] = suf[i + 1] + piles[i];
        // dp[i][m] = most stones the player to move can get from piles i.. with parameter M = m
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
        for (int i = n - 1; i >= 0; i--)
            for (int m = 1; m <= n; m++) {
                if (i + 2 * m >= n) { dp[i][m] = suf[i]; continue; }  // can take everything left
                int best = 0;
                for (int x = 1; x <= 2 * m; x++)
                    // I get everything from i on, minus what the opponent then gets
                    best = max(best, suf[i] - dp[i + x][min(n, max(m, x))]);
                dp[i][m] = best;
            }
        return dp[0][1];
    }
};
// ---- tests ----
// returns (alice - bob) style: stones the current player gets from i with M
int brute(vector<int>& p, int i, int m) {
    int n = p.size(); if (i >= n) return 0;
    int rest = 0; for (int j = i; j < n; j++) rest += p[j];
    int best = 0;
    for (int x = 1; x <= 2 * m && i + x <= n; x++) best = max(best, rest - brute(p, i + x, max(m, x)));
    return best;
}
int main() {
    bool ok = true;
    vector<int> a = {2,7,9,4,4}, b = {1,2,3,4,5,100};
    if (Solution().stoneGameII(a) != 10) { ok = false; cout << "FAIL 1140 ex1\n"; }
    if (Solution().stoneGameII(b) != 104) { ok = false; cout << "FAIL 1140 ex2\n"; }
    mt19937 rng(16);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> v(n); for (auto& x : v) x = rng() % 20 + 1;
        if (brute(v, 0, 1) != Solution().stoneGameII(v)) { ok = false; cout << "FAIL 1140 brute\n"; }
    }
    if (ok) cout << "OK 1140\n";
}
