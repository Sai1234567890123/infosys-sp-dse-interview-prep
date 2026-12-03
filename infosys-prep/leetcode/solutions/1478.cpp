// LC 1478 Allocate Mailboxes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minDistance(vector<int>& houses, int k) {
        sort(houses.begin(), houses.end());
        int n = houses.size();
        // cost[i][j]: one mailbox for houses i..j, placed at the median
        vector<vector<int>> cost(n, vector<int>(n, 0));
        for (int i = n - 1; i >= 0; i--)
            for (int j = i + 1; j < n; j++)
                cost[i][j] = cost[i + 1][j - 1] + houses[j] - houses[i];  // peel the two outer houses
        const int INF = 1e9;
        // dp[g][j]: first j houses served by g mailboxes
        vector<vector<int>> dp(k + 1, vector<int>(n + 1, INF));
        dp[0][0] = 0;
        for (int g = 1; g <= k; g++)
            for (int j = 1; j <= n; j++)
                for (int i = g; i <= j; i++)            // last group is houses i-1..j-1
                    if (dp[g - 1][i - 1] < INF)
                        dp[g][j] = min(dp[g][j], dp[g - 1][i - 1] + cost[i - 1][j - 1]);
        return dp[k][n];
    }
};
// ---- tests ----
int brute(vector<int> h, int k) {   // try every set of k mailbox positions among house positions
    int n = h.size(), best = INT_MAX;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (__builtin_popcount(mask) != k) continue;
        int s = 0;
        for (int i = 0; i < n; i++) {
            int d = INT_MAX;
            for (int j = 0; j < n; j++) if (mask >> j & 1) d = min(d, abs(h[i] - h[j]));
            s += d;
        }
        best = min(best, s);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> h{1,4,8,10,20}; ok &= Solution().minDistance(h, 3) == 5; }
    { vector<int> h{2,3,5,12,18}; ok &= Solution().minDistance(h, 2) == 9; }
    if (!ok) { cout << "FAIL 1478 examples\n"; return 0; }
    mt19937 rng(11);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 9; set<int> s; while ((int)s.size() < n) s.insert(1 + rng() % 50);
        vector<int> h(s.begin(), s.end()); shuffle(h.begin(), h.end(), rng);
        int k = 1 + rng() % n;
        vector<int> c = h;
        if (Solution().minDistance(c, k) != brute(h, k)) { cout << "FAIL 1478 brute\n"; return 0; }
    }
    cout << "OK 1478\n";
}
