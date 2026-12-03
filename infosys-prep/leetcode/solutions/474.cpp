// LC 474 Ones and Zeroes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findMaxForm(vector<string>& strs, int m, int n) {
        // dp[i][j] = largest subset using at most i zeros and j ones (0/1 knapsack, two capacities)
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        for (auto& s : strs) {
            int z = count(s.begin(), s.end(), '0'), o = s.size() - z;
            for (int i = m; i >= z; i--)      // go downwards so each string is used at most once
                for (int j = n; j >= o; j--)
                    dp[i][j] = max(dp[i][j], dp[i - z][j - o] + 1);
        }
        return dp[m][n];
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<string> a = {"10","0001","111001","1","0"}, b = {"10","0","1"};
    if (Solution().findMaxForm(a, 5, 3) != 4) { ok = false; cout << "FAIL 474 ex1\n"; }
    if (Solution().findMaxForm(b, 1, 1) != 2) { ok = false; cout << "FAIL 474 ex2\n"; }
    mt19937 rng(20);
    for (int t = 0; t < 300; t++) {
        int k = rng() % 8 + 1, m = rng() % 6 + 1, n = rng() % 6 + 1; vector<string> s(k);
        for (auto& x : s) { int l = rng() % 4 + 1; for (int i = 0; i < l; i++) x += "01"[rng() % 2]; }
        int best = 0;
        for (int mask = 0; mask < (1 << k); mask++) { int z = 0, o = 0;
            for (int i = 0; i < k; i++) if (mask >> i & 1) for (char c : s[i]) (c == '0' ? z : o)++;
            if (z <= m && o <= n) best = max(best, __builtin_popcount(mask)); }
        if (Solution().findMaxForm(s, m, n) != best) { ok = false; cout << "FAIL 474 brute\n"; break; }
    }
    if (ok) cout << "OK 474\n";
}
