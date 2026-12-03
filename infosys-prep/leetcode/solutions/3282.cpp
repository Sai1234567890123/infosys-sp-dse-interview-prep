// LC 3282 Reach End of Array With Max Score
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long findMaximumScore(vector<int>& nums) {
        // each unit step from k to k+1 earns the value of the index we jumped from;
        // best is to always stand on the largest value seen so far
        long long score = 0;
        int best = 0;
        for (int k = 0; k + 1 < (int)nums.size(); k++) {
            best = max(best, nums[k]);     // jump on only when a bigger value appears
            score += best;
        }
        return score;
    }
};
// ---- tests ----
long long brute(vector<int>& a) {          // O(n^2) DP
    int n = a.size(); vector<long long> dp(n, LLONG_MIN); dp[0] = 0;
    for (int j = 1; j < n; j++) for (int i = 0; i < j; i++) dp[j] = max(dp[j], dp[i] + (long long)(j - i) * a[i]);
    return dp[n - 1];
}
int main() {
    bool ok = true;
    { vector<int> a{1,3,1,5}; ok &= Solution().findMaximumScore(a) == 7; }
    { vector<int> a{4,3,1,3,2}; ok &= Solution().findMaximumScore(a) == 16; }
    mt19937 rng(61);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 10;
        if (Solution().findMaximumScore(a) != brute(a)) { ok = false; cout << "FAIL 3282 case\n"; }
    }
    cout << (ok ? "OK 3282" : "FAIL 3282") << "\n";
}
