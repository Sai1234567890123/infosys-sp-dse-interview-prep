// LC 2944 Minimum Number of Coins for Fruits
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumCoins(vector<int>& prices) {
        int n = prices.size();
        // dp[i] (1-indexed): min coins to get fruits i..n given that we buy fruit i
        vector<int> dp(n + 2, 0);
        for (int i = n; i >= 1; i--) {
            if (2 * i >= n) { dp[i] = prices[i - 1]; continue; }   // buying i covers the rest for free
            int best = INT_MAX;
            for (int j = i + 1; j <= 2 * i + 1; j++) best = min(best, dp[j]);   // next bought fruit
            dp[i] = prices[i - 1] + best;
        }
        return dp[1];
    }
};
// ---- tests ----
int brute(const vector<int>& p) {
    int n = p.size(), best = INT_MAX;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (!(mask & 1)) continue;
        bool ok = true; int cost = 0;
        for (int j = 1; j <= n; j++) {
            if (mask >> (j - 1) & 1) { cost += p[j - 1]; continue; }
            bool cov = false;
            for (int i = 1; i < j; i++) if ((mask >> (i - 1) & 1) && j <= 2 * i) cov = true;
            if (!cov) ok = false;
        }
        if (ok) best = min(best, cost);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{3,1,2}; ok &= Solution().minimumCoins(a) == 4; }
    { vector<int> a{1,10,1,1}; ok &= Solution().minimumCoins(a) == 2; }
    { vector<int> a{26,18,6,12,49,7,45,45}; ok &= Solution().minimumCoins(a) == 39; }
    mt19937 rng(2944);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 20;
        if (Solution().minimumCoins(a) != brute(a)) { ok = false; cout << "FAIL 2944 brute\n"; }
    }
    cout << (ok ? "OK 2944" : "FAIL 2944") << "\n";
}
