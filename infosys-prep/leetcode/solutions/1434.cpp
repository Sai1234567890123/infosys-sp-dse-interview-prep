// LC 1434 Number of Ways to Wear Different Hats to Each Other
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberWays(vector<vector<int>>& hats) {
        const int MOD = 1'000'000'007;
        int n = hats.size(), full = (1 << n) - 1;
        vector<vector<int>> likedBy(41);              // hat -> people who like it (flip the view: 40 hats, 10 people)
        for (int p = 0; p < n; p++)
            for (int h : hats[p]) likedBy[h].push_back(p);
        vector<long long> dp(1 << n, 0);              // dp[mask] = ways where exactly the people in mask have hats
        dp[0] = 1;
        for (int h = 1; h <= 40; h++) {
            vector<long long> nd = dp;                // option 1: nobody wears hat h
            for (int mask = 0; mask <= full; mask++) {
                if (!dp[mask]) continue;
                for (int p : likedBy[h])              // option 2: hat h goes to one person without a hat
                    if (!(mask >> p & 1)) nd[mask | 1 << p] = (nd[mask | 1 << p] + dp[mask]) % MOD;
            }
            dp = nd;
        }
        return dp[full];
    }
};
// ---- tests ----
long long brute(vector<vector<int>>& hats, int p, vector<bool>& used) {
    if (p == (int)hats.size()) return 1;
    long long c = 0;
    for (int h : hats[p]) if (!used[h]) { used[h] = true; c += brute(hats, p + 1, used); used[h] = false; }
    return c;
}
int main() {
    bool good = true;
    auto check = [&](vector<vector<int>> h, int exp) {
        int got = Solution().numberWays(h);
        if (got != exp) { good = false; printf("FAIL 1434 got %d exp %d\n", got, exp); }
    };
    check({{3,4},{4,5},{5}}, 1);
    check({{3,5,1},{3,5}}, 4);
    check({{1,2,3,4},{1,2,3,4},{1,2,3,4},{1,2,3,4}}, 24);
    mt19937 rng(48);
    for (int t = 0; t < 300 && good; t++) {
        int n = 1 + rng() % 5;
        vector<vector<int>> h(n);
        for (auto& v : h) {
            for (int x = 1; x <= 40; x++) if (rng() % 8 == 0) v.push_back(x);
            if (v.empty()) v.push_back(1 + rng() % 40);
        }
        vector<bool> used(41, false);
        check(h, (int)(brute(h, 0, used) % 1000000007));
    }
    if (good) puts("OK 1434");
}
