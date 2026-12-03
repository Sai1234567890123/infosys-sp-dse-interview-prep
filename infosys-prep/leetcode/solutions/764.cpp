// LC 764 Largest Plus Sign
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int orderOfLargestPlusSign(int n, vector<vector<int>>& mines) {
        vector<vector<int>> g(n, vector<int>(n, 1));
        for (auto& m : mines) g[m[0]][m[1]] = 0;
        // dp[r][c] ends as min over 4 directions of the run of 1s ending at (r,c)
        vector<vector<int>> dp(n, vector<int>(n, n));
        for (int r = 0; r < n; r++) {
            int run = 0;
            for (int c = 0; c < n; c++) { run = g[r][c] ? run + 1 : 0; dp[r][c] = min(dp[r][c], run); }      // from left
            run = 0;
            for (int c = n - 1; c >= 0; c--) { run = g[r][c] ? run + 1 : 0; dp[r][c] = min(dp[r][c], run); } // from right
        }
        for (int c = 0; c < n; c++) {
            int run = 0;
            for (int r = 0; r < n; r++) { run = g[r][c] ? run + 1 : 0; dp[r][c] = min(dp[r][c], run); }      // from top
            run = 0;
            for (int r = n - 1; r >= 0; r--) { run = g[r][c] ? run + 1 : 0; dp[r][c] = min(dp[r][c], run); } // from bottom
        }
        int best = 0;
        for (auto& row : dp) for (int v : row) best = max(best, v);   // order = shortest arm incl. centre
        return best;
    }
};
// ---- tests ----
int brute(int n, vector<vector<int>>& mines) {
    vector<vector<int>> g(n, vector<int>(n, 1)); for (auto& m : mines) g[m[0]][m[1]] = 0;
    int best = 0;
    for (int r = 0; r < n; r++) for (int c = 0; c < n; c++)
        for (int k = 1; k <= n; k++) {
            bool good = true;
            for (int d = 0; d < k && good; d++) {
                if (r - d < 0 || r + d >= n || c - d < 0 || c + d >= n) { good = false; break; }
                if (!g[r - d][c] || !g[r + d][c] || !g[r][c - d] || !g[r][c + d]) good = false;
            }
            if (good) best = max(best, k); else break;
        }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> m{{4,2}}; ok &= Solution().orderOfLargestPlusSign(5, m) == 2; }
    { vector<vector<int>> m{{0,0}}; ok &= Solution().orderOfLargestPlusSign(1, m) == 0; }
    mt19937 rng(101);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 9; set<pair<int,int>> s; int k = 1 + rng() % (n * n);
        for (int t = 0; t < k; t++) s.insert({(int)(rng() % n), (int)(rng() % n)});
        vector<vector<int>> m; for (auto [a, b] : s) m.push_back({a, b});
        if (Solution().orderOfLargestPlusSign(n, m) != brute(n, m)) { ok = false; cout << "FAIL 764 case\n"; }
    }
    cout << (ok ? "OK 764" : "FAIL 764") << "\n";
}
