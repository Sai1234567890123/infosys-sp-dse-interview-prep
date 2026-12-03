// LC 377 Combination Sum IV
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int combinationSum4(vector<int>& nums, int target) {
        // dp[s] = number of ordered sequences summing to s; order matters, so loop sums outside
        vector<unsigned long long> dp(target + 1, 0);
        dp[0] = 1;
        for (int s = 1; s <= target; s++)
            for (int x : nums)
                if (x <= s) dp[s] += dp[s - x];   // last element is x
        // intermediate values can overflow, but the final answer fits in 32-bit (unsigned wraps safely)
        return (int)dp[target];
    }
};
// ---- tests ----
int brute(const vector<int>& a, int t) { if (t == 0) return 1; int r = 0; for (int x : a) if (x <= t) r += brute(a, t - x); return r; }
int main() {
    bool ok = true;
    { vector<int> a{1,2,3}; ok &= Solution().combinationSum4(a, 4) == 7; }
    { vector<int> a{9}; ok &= Solution().combinationSum4(a, 3) == 0; }
    mt19937 rng(377);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 4; set<int> s; while ((int)s.size() < n) s.insert(1 + rng() % 8); vector<int> a(s.begin(), s.end());
        int t = 1 + rng() % 15; if (Solution().combinationSum4(a, t) != brute(a, t)) ok = false;
    }
    cout << (ok ? "OK 377" : "FAIL 377") << "\n";
}
