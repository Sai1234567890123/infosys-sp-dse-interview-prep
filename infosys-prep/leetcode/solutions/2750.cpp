// LC 2750 Ways to Split Array Into Good Subarrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfGoodSubarraySplits(vector<int>& nums) {
        const long long MOD = 1e9 + 7;
        long long ways = 1;
        int prev = -1;                        // index of the previous 1
        for (int i = 0; i < (int)nums.size(); i++) {
            if (nums[i] != 1) continue;
            // between two consecutive 1s at prev and i there are (i - prev) places to cut
            if (prev != -1) ways = ways * (i - prev) % MOD;
            prev = i;
        }
        return prev == -1 ? 0 : (int)ways;    // no 1 at all: no good split
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{0,1,0,0,1}; ok &= Solution().numberOfGoodSubarraySplits(a) == 3; }
    { vector<int> a{0,1,0}; ok &= Solution().numberOfGoodSubarraySplits(a) == 1; }
    mt19937 rng(131);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto& v : a) v = rng() % 3 == 0;
        vector<long long> dp(n + 1, 0); dp[0] = 1;   // dp[i] = ways to split the first i elements
        for (int i = 1; i <= n; i++) for (int j = 0; j < i; j++) { int ones = 0; for (int t = j; t < i; t++) ones += a[t]; if (ones == 1) dp[i] += dp[j]; }
        if (Solution().numberOfGoodSubarraySplits(a) != dp[n] % 1000000007) ok = false;
    }
    { vector<int> a(100000, 0); for (int i = 0; i < 100000; i += 2) a[i] = 1; long long w = 1; for (int i = 1; i < 50000; i++) w = w * 2 % 1000000007; ok &= Solution().numberOfGoodSubarraySplits(a) == w; }
    cout << (ok ? "OK 2750" : "FAIL 2750") << "\n";
}
