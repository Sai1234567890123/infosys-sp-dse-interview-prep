// LC 2830 Maximize the Profit as the Salesman
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximizeTheProfit(int n, vector<vector<int>>& offers) {
        vector<vector<pair<int,int>>> endsAt(n);   // endsAt[e] = list of (start, gold) for offers ending at house e
        for (auto& o : offers) endsAt[o[1]].push_back({o[0], o[2]});
        vector<int> dp(n + 1, 0);                  // dp[i] = best gold using only houses 0..i-1
        for (int i = 0; i < n; i++) {
            dp[i + 1] = dp[i];                     // house i unsold (or not the end of a sale)
            for (auto [s, g] : endsAt[i])
                dp[i + 1] = max(dp[i + 1], dp[s] + g);   // sell s..i to this buyer
        }
        return dp[n];
    }
};
// ---- tests ----
int brute(int n, const vector<vector<int>>& offers) {
    int m = offers.size(), best = 0;
    for (int mask = 0; mask < (1 << m); mask++) {
        vector<int> used(n, 0); int g = 0; bool good = true;
        for (int i = 0; i < m && good; i++) if (mask >> i & 1) {
            g += offers[i][2];
            for (int h = offers[i][0]; h <= offers[i][1]; h++) if (used[h]++) good = false;
        }
        if (good) best = max(best, g);
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](int n, vector<vector<int>> offers, int exp) {
        int got = Solution().maximizeTheProfit(n, offers);
        if (got != exp) { ok = false; cout << "FAIL 2830 got " << got << " exp " << exp << "\n"; }
    };
    chk(5, {{0,0,1},{0,2,2},{1,3,2}}, 3);
    chk(5, {{0,0,1},{0,2,10},{1,3,2}}, 10);
    mt19937 rng(163);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 8, m = 1 + rng() % 9; vector<vector<int>> offers(m);
        for (auto& o : offers) { int s = rng() % n, e = s + rng() % (n - s); o = {s, e, 1 + (int)(rng() % 10)}; }
        chk(n, offers, brute(n, offers));
    }
    cout << (ok ? "OK 2830" : "FAIL 2830") << "\n";
}
