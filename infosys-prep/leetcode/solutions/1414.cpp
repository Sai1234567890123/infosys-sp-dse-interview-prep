// LC 1414 Find the Minimum Number of Fibonacci Numbers Whose Sum Is K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findMinFibonacciNumbers(int k) {
        vector<int> fib = {1, 2};
        while (fib.back() <= k - fib[fib.size() - 2]) fib.push_back(fib.back() + fib[fib.size() - 2]);
        int cnt = 0;
        for (int i = fib.size() - 1; i >= 0 && k > 0; i--)
            if (fib[i] <= k) { k -= fib[i]; cnt++; }   // always take the largest Fibonacci <= k
        return cnt;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int k, int exp) { int r = Solution().findMinFibonacciNumbers(k); if (r != exp) { ok = false; printf("FAIL 1414 %d got %d exp %d\n", k, r, exp); } };
    chk(7, 2); chk(10, 2); chk(19, 3);
    const int M = 3000; vector<int> f = {1, 2}; while (f.back() < M) f.push_back(f.back() + f[f.size() - 2]);
    vector<int> dp(M + 1, 1e9); dp[0] = 0;   // brute: unbounded coin change with Fibonacci coins
    for (int x = 1; x <= M; x++) for (int c : f) if (c <= x) dp[x] = min(dp[x], dp[x - c] + 1);
    for (int x = 1; x <= M; x++) chk(x, dp[x]);
    if (ok) puts("OK 1414");
}
