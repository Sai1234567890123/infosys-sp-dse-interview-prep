// LC 2008 Maximum Earnings From Taxi
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxTaxiEarnings(int n, vector<vector<int>>& rides) {
        vector<vector<pair<int,int>>> endsAt(n + 1);   // endsAt[e] = (start, tip) of rides that end at point e
        for (auto& r : rides) endsAt[r[1]].push_back({r[0], r[2]});
        vector<long long> dp(n + 1, 0);                // dp[p] = best earnings once the taxi is at point p
        for (int p = 2; p <= n; p++) {
            dp[p] = dp[p - 1];                         // drive from p-1 to p empty
            for (auto [s, tip] : endsAt[p])            // or finish a ride s -> p here
                dp[p] = max(dp[p], dp[s] + (p - s) + tip);
        }
        return dp[n];
    }
};
// ---- tests ----
long long brute(int n, const vector<vector<int>>& rides) {
    int m = rides.size(); long long best = 0;
    for (int mask = 0; mask < (1 << m); mask++) {
        long long g = 0; bool good = true;
        for (int i = 0; i < m && good; i++) if (mask >> i & 1) {
            g += rides[i][1] - rides[i][0] + rides[i][2];
            for (int j = i + 1; j < m; j++) if (mask >> j & 1)
                if (rides[i][0] < rides[j][1] && rides[j][0] < rides[i][1]) good = false;   // overlapping trips
        }
        if (good) best = max(best, g);
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](int n, vector<vector<int>> rides, long long exp) {
        long long got = Solution().maxTaxiEarnings(n, rides);
        if (got != exp) { ok = false; cout << "FAIL 2008 got " << got << " exp " << exp << "\n"; }
    };
    chk(5, {{2,5,4},{1,5,1}}, 7);
    chk(20, {{1,6,1},{3,10,2},{10,12,3},{11,12,2},{12,15,2},{13,18,1}}, 20);
    mt19937 rng(167);
    for (int it = 0; it < 500; it++) {
        int n = 2 + rng() % 10, m = 1 + rng() % 9; vector<vector<int>> rides(m);
        for (auto& r : rides) { int s = 1 + rng() % (n - 1); int e = s + 1 + rng() % (n - s); r = {s, e, 1 + (int)(rng() % 6)}; }
        chk(n, rides, brute(n, rides));
    }
    cout << (ok ? "OK 2008" : "FAIL 2008") << "\n";
}
