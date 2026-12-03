// LC 1563 Stone Game V
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int stoneGameV(vector<int>& stoneValue) {
        int n = stoneValue.size();
        vector<long long> pre(n + 1, 0);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + stoneValue[i];
        // dp[i][j] = best score Alice can still get from row i..j
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int len = 2; len <= n; len++)
            for (int i = 0; i + len - 1 < n; i++) {
                int j = i + len - 1, best = 0;
                for (int k = i; k < j; k++) {                     // split into [i..k] and [k+1..j]
                    long long L = pre[k + 1] - pre[i], R = pre[j + 1] - pre[k + 1];
                    if (L < R) best = max<long long>(best, L + dp[i][k]);          // keep the smaller side
                    else if (L > R) best = max<long long>(best, R + dp[k + 1][j]);
                    else best = max<long long>(best, L + max(dp[i][k], dp[k + 1][j]));  // tie: Alice chooses
                }
                dp[i][j] = best;
            }
        return dp[0][n - 1];
    }
};
// ---- tests ----
long long brute(vector<int> v) {
    if (v.size() <= 1) return 0;
    long long best = 0;
    for (size_t k = 1; k < v.size(); k++) {
        vector<int> l(v.begin(), v.begin() + k), r(v.begin() + k, v.end());
        long long L = accumulate(l.begin(), l.end(), 0LL), R = accumulate(r.begin(), r.end(), 0LL);
        if (L < R) best = max(best, L + brute(l)); else if (L > R) best = max(best, R + brute(r));
        else best = max(best, L + max(brute(l), brute(r)));
    }
    return best;
}
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {6,2,3,4,5,5}, b = {7,7,7,7,7,7,7}, c = {4};
    ok &= sol.stoneGameV(a) == 18;
    ok &= sol.stoneGameV(b) == 28;
    ok &= sol.stoneGameV(c) == 0;
    mt19937 rng(1563);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 8 + 1; vector<int> v(n); for (int& x : v) x = rng() % 6 + 1;
        if (sol.stoneGameV(v) != brute(v)) ok = false;
    }
    vector<int> big(500); for (int& x : big) x = rng() % 1000000 + 1;
    auto t0 = clock(); sol.stoneGameV(big); if ((clock() - t0) * 1.0 / CLOCKS_PER_SEC > 1.0) ok = false;
    puts(ok ? "OK 1563" : "FAIL 1563");
}
