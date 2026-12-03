// LC 2218 Maximum Value of K Coins From Piles
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxValueOfCoins(vector<vector<int>>& piles, int k) {
        vector<int> dp(k + 1, INT_MIN);       // dp[j] = best value taking exactly j coins from piles seen so far
        dp[0] = 0;
        for (auto& p : piles) {
            vector<int> nd = dp;              // take 0 coins from this pile
            int pre = 0;
            for (int t = 1; t <= (int)p.size() && t <= k; t++) {
                pre += p[t - 1];              // top t coins of this pile (group knapsack: pick one option)
                for (int j = t; j <= k; j++)
                    if (dp[j - t] != INT_MIN) nd[j] = max(nd[j], dp[j - t] + pre);
            }
            dp = nd;
        }
        return dp[k];
    }
};
// ---- tests ----
int bruteRec(vector<vector<int>>& p, size_t i, int k) {
    if (i == p.size()) return k == 0 ? 0 : INT_MIN / 2;
    int best = INT_MIN / 2, pre = 0;
    for (int t = 0; t <= (int)p[i].size() && t <= k; t++) { if (t) pre += p[i][t - 1]; best = max(best, pre + bruteRec(p, i + 1, k - t)); }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> a = {{1,100,3},{7,8,9}};
    vector<vector<int>> b = {{100},{100},{100},{100},{100},{100},{1,1,1,1,1,1,700}};
    if (Solution().maxValueOfCoins(a, 2) != 101) { ok = false; cout << "FAIL 2218 ex1\n"; }
    if (Solution().maxValueOfCoins(b, 7) != 706) { ok = false; cout << "FAIL 2218 ex2\n"; }
    mt19937 rng(5);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 4 + 1, tot = 0; vector<vector<int>> p(n);
        for (auto& x : p) { int m = rng() % 4 + 1; tot += m; for (int j = 0; j < m; j++) x.push_back(rng() % 20 + 1); }
        int k = rng() % tot + 1;
        if (Solution().maxValueOfCoins(p, k) != bruteRec(p, 0, k)) { ok = false; cout << "FAIL 2218 brute\n"; }
    }
    if (ok) cout << "OK 2218\n";
}
