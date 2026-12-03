// LC 2310 Sum of Numbers With Units Digit K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumNumbers(int num, int k) {
        if (num == 0) return 0;                      // empty set
        // n numbers ending in k sum to n*k + 10*(something), and each can absorb any multiple of 10,
        // so n works iff n*k <= num and (num - n*k) % 10 == 0. Units digits repeat every 10, so n <= 10.
        for (int n = 1; n <= 10; n++)
            if (n * k <= num && (num - n * k) % 10 == 0) return n;
        return -1;
    }
};
// ---- tests ----
int brute(int num, int k) {                          // unbounded knapsack over all positive numbers ending in k
    vector<int> dp(num + 1, INT_MAX); dp[0] = 0;
    for (int s = 1; s <= num; s++)
        for (int x = (k == 0 ? 10 : k); x <= s; x += 10)
            if (dp[s - x] != INT_MAX) dp[s] = min(dp[s], dp[s - x] + 1);
    return dp[num] == INT_MAX ? -1 : dp[num];
}
int main() {
    bool ok = true;
    ok &= Solution().minimumNumbers(58, 9) == 2;
    ok &= Solution().minimumNumbers(37, 2) == -1;
    ok &= Solution().minimumNumbers(0, 7) == 0;
    if (!ok) cout << "FAIL 2310 example\n";
    for (int num = 0; num <= 300 && ok; num++) for (int k = 0; k <= 9 && ok; k++)
        if (Solution().minimumNumbers(num, k) != brute(num, k)) { ok = false; cout << "FAIL 2310 brute " << num << " " << k << "\n"; }
    if (ok) cout << "OK 2310\n";
}
