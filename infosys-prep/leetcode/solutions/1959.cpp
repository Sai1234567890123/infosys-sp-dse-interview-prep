// LC 1959 Minimum Total Space Wasted With K Resizing Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minSpaceWastedKResizing(vector<int>& nums, int k) {
        int n = nums.size();
        const long long INF = LLONG_MAX / 4;
        // k resizes = split the array into at most k+1 segments; a segment wastes max*len - sum
        // dp[p][i] = min waste for the first i elements using p segments
        vector<vector<long long>> dp(k + 2, vector<long long>(n + 1, INF));
        dp[0][0] = 0;
        for (int p = 1; p <= k + 1; p++)
            for (int i = 1; i <= n; i++) {
                long long mx = 0, sum = 0;
                for (int j = i; j >= 1; j--) {          // last segment is nums[j-1..i-1]
                    mx = max(mx, (long long)nums[j - 1]);
                    sum += nums[j - 1];
                    if (dp[p - 1][j - 1] < INF)
                        dp[p][i] = min(dp[p][i], dp[p - 1][j - 1] + mx * (i - j + 1) - sum);
                }
            }
        long long ans = INF;
        for (int p = 1; p <= k + 1; p++) ans = min(ans, dp[p][n]);   // using fewer segments is allowed
        return (int)ans;
    }
};
// ---- tests ----
long long brute(vector<int>& a, int k) { // try every set of cut positions
    int n = a.size(); long long best = LLONG_MAX;
    for (int m = 0; m < (1 << (n - 1)); m++) {
        if (__builtin_popcount(m) > k) continue;
        long long w = 0; int st = 0;
        for (int i = 0; i < n; i++) if (i == n - 1 || (m >> i & 1)) {
            int mx = *max_element(a.begin() + st, a.begin() + i + 1); long long s = accumulate(a.begin() + st, a.begin() + i + 1, 0LL);
            w += (long long)mx * (i - st + 1) - s; st = i + 1; }
        best = min(best, w);
    }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{10,20},{10,20,30},{10,20,15,30,20}}; vector<int> ks = {0,1,2}, out = {10,10,15};
    for (int i = 0; i < 3; i++) if (Solution().minSpaceWastedKResizing(in[i], ks[i]) != out[i]) { ok = false; cout << "FAIL 1959 ex" << i + 1 << "\n"; }
    mt19937 rng(11);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 8 + 1, k = rng() % n; vector<int> a(n); for (auto& x : a) x = rng() % 20 + 1;
        if (Solution().minSpaceWastedKResizing(a, k) != brute(a, k)) { ok = false; cout << "FAIL 1959 brute\n"; }
    }
    if (ok) cout << "OK 1959\n";
}
