// LC 1043 Partition Array for Maximum Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSumAfterPartitioning(vector<int>& arr, int k) {
        int n = arr.size();
        vector<int> dp(n + 1, 0);                    // dp[i] = best sum for the first i elements
        for (int i = 1; i <= n; i++) {
            int mx = 0;
            for (int len = 1; len <= k && len <= i; len++) {   // last block = arr[i-len .. i-1]
                mx = max(mx, arr[i - len]);
                dp[i] = max(dp[i], dp[i - len] + mx * len);
            }
        }
        return dp[n];
    }
};
// ---- tests ----
long long brute(vector<int>& a, int k) {   // try every set of cut points
    int n = a.size(); long long best = 0;
    for (int m = 0; m < (1 << (n - 1)); m++) {
        long long s = 0; int st = 0; bool okk = true;
        for (int i = 0; i < n; i++) if (i == n - 1 || (m >> i & 1)) {
            if (i - st + 1 > k) { okk = false; break; }
            s += (long long)*max_element(a.begin() + st, a.begin() + i + 1) * (i - st + 1); st = i + 1;
        }
        if (okk) best = max(best, s);
    }
    return best;
}
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,15,7,9,2,5,10}, b = {1,4,1,5,7,3,6,1,9,9,3}, c = {1};
    ok &= sol.maxSumAfterPartitioning(a, 3) == 84;
    ok &= sol.maxSumAfterPartitioning(b, 4) == 83;
    ok &= sol.maxSumAfterPartitioning(c, 1) == 1;
    mt19937 rng(16);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 10 + 1, k = rng() % n + 1; vector<int> v(n); for (int& x : v) x = rng() % 50;
        if (sol.maxSumAfterPartitioning(v, k) != brute(v, k)) ok = false;
    }
    puts(ok ? "OK 1043" : "FAIL 1043");
}
