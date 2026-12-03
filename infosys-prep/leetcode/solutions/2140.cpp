// LC 2140 Solving Questions With Brainpower
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long mostPoints(vector<vector<int>>& questions) {
        int n = questions.size();
        vector<long long> dp(n + 1, 0);   // dp[i] = best points from questions i..n-1
        for (int i = n - 1; i >= 0; i--) {
            int pts = questions[i][0], skip = questions[i][1];
            int nxt = min(n, i + skip + 1);           // first question we may answer after solving i
            dp[i] = max(dp[i + 1], pts + dp[nxt]);    // skip i, or solve i
        }
        return dp[0];
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> q{{3,2},{4,3},{4,4},{2,5}}; ok &= Solution().mostPoints(q) == 5; }
    { vector<vector<int>> q{{1,1},{2,2},{3,3},{4,4},{5,5}}; ok &= Solution().mostPoints(q) == 7; }
    mt19937 rng(23);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<vector<int>> q(n);
        for (auto& v : q) v = {1 + (int)(rng() % 20), 1 + (int)(rng() % 4)};
        long long want = 0;
        for (int mask = 0; mask < (1 << n); mask++) {       // every subset, check it is allowed
            long long s = 0; int blockedUntil = -1; bool good = true;
            for (int i = 0; i < n; i++) if (mask >> i & 1) {
                if (i <= blockedUntil) { good = false; break; }
                s += q[i][0]; blockedUntil = i + q[i][1];
            }
            if (good) want = max(want, s);
        }
        if (Solution().mostPoints(q) != want) ok = false;
    }
    cout << (ok ? "OK 2140" : "FAIL 2140") << "\n";
}
