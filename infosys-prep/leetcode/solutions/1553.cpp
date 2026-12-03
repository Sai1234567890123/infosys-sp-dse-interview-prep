// LC 1553 Minimum Number of Days to Eat N Oranges
#include <bits/stdc++.h>
using namespace std;
class Solution {
    unordered_map<int, int> memo;
public:
    int minDays(int n) {
        if (n <= 1) return n;                       // 0 -> 0 days, 1 -> eat it in 1 day
        auto it = memo.find(n);
        if (it != memo.end()) return it->second;
        // only eat single oranges to reach a multiple of 2 (or 3), then halve (or cut to a third)
        int viaHalf  = n % 2 + 1 + minDays(n / 2);
        int viaThird = n % 3 + 1 + minDays(n / 3);
        return memo[n] = min(viaHalf, viaThird);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().minDays(10) == 4;
    ok &= Solution().minDays(6) == 3;
    // brute: plain DP over every value 0..N using all three actions
    const int N = 20000;
    vector<int> dp(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        dp[i] = dp[i - 1] + 1;
        if (i % 2 == 0) dp[i] = min(dp[i], dp[i / 2] + 1);
        if (i % 3 == 0) dp[i] = min(dp[i], dp[i / 3] + 1);
    }
    mt19937 rng(1553);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % N;
        if (Solution().minDays(n) != dp[n]) { ok = false; cout << "FAIL 1553 brute " << n << "\n"; }
    }
    ok &= Solution().minDays(2000000000) > 0;   // runs fast on the max input
    cout << (ok ? "OK 1553" : "FAIL 1553") << "\n";
}
