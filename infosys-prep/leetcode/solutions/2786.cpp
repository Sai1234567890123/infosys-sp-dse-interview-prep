// LC 2786 Visit Array Positions to Maximize Score
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxScore(vector<int>& nums, int x) {
        const long long NEG = LLONG_MIN / 4;
        // best[p] = max score of a path from index 0 whose last visited value has parity p
        long long best[2] = {NEG, NEG};
        best[nums[0] % 2] = nums[0];
        for (size_t i = 1; i < nums.size(); i++) {
            int p = nums[i] % 2;
            long long cur = max(best[p], best[1 - p] - x) + nums[i];  // come from same parity free, other parity costs x
            best[p] = max(best[p], cur);                             // or skip nums[i]
        }
        return max(best[0], best[1]);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{2,3,6,1,9,2}; ok &= Solution().maxScore(a, 5) == 13; }
    { vector<int> a{2,4,6,8}; ok &= Solution().maxScore(a, 3) == 20; }
    mt19937 rng(17);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 9, x = 1 + rng() % 10; vector<int> a(n); for (auto& v : a) v = 1 + rng() % 12;
        vector<long long> dp(n); dp[0] = a[0]; long long want = a[0];   // O(n^2) DP
        for (int j = 1; j < n; j++) {
            dp[j] = LLONG_MIN;
            for (int i = 0; i < j; i++) dp[j] = max(dp[j], dp[i] + a[j] - ((a[i] % 2 != a[j] % 2) ? x : 0));
            want = max(want, dp[j]);
        }
        if (Solution().maxScore(a, x) != want) ok = false;
    }
    cout << (ok ? "OK 2786" : "FAIL 2786") << "\n";
}
