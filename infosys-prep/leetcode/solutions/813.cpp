// LC 813 Largest Sum of Averages
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    double largestSumOfAverages(vector<int>& nums, int k) {
        int n = nums.size();
        vector<double> pre(n + 1, 0);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + nums[i];
        auto avg = [&](int i, int j) { return (pre[j] - pre[i]) / (j - i); };  // average of nums[i..j-1]
        // dp[i] = best score for suffix nums[i..] using at most g groups (g grows each round)
        vector<double> dp(n);
        for (int i = 0; i < n; i++) dp[i] = avg(i, n);                // g = 1
        for (int g = 2; g <= k; g++)
            for (int i = 0; i < n; i++)                               // increasing i reads old dp[j>i]
                for (int j = i + 1; j < n; j++)                       // first group is nums[i..j-1]
                    dp[i] = max(dp[i], avg(i, j) + dp[j]);
        return dp[0];
    }
};
// ---- tests ----
double brute(vector<int>& a, int k) {
    int n = a.size(); double best = 0;
    for (int m = 0; m < (1 << (n - 1)); m++) { if (__builtin_popcount(m) + 1 > k) continue; double s = 0, sum = 0; int c = 0;
        for (int i = 0; i < n; i++) { sum += a[i]; c++; if (i == n - 1 || (m >> i & 1)) { s += sum / c; sum = 0; c = 0; } } best = max(best, s); }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{9,1,2,3,9}; ok &= fabs(Solution().largestSumOfAverages(a,3) - 20.0) < 1e-6; }
    { vector<int> a{1,2,3,4,5,6,7}; ok &= fabs(Solution().largestSumOfAverages(a,4) - 20.5) < 1e-6; }
    mt19937 rng(24);
    for (int t = 0; t < 300 && ok; t++) { int n = 1 + rng() % 9, k = 1 + rng() % n; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 20; ok &= fabs(Solution().largestSumOfAverages(a,k) - brute(a,k)) < 1e-6; }
    puts(ok ? "OK 813" : "FAIL 813");
}
