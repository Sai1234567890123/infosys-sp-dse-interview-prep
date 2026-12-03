// LC 1420 Build Array Where You Can Find The Maximum Exactly K Comparisons
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numOfArrays(int n, int m, int k) {
        const long long MOD = 1e9 + 7;
        if (k == 0) return 0;                    // the first element always costs 1
        // dp[j][c] = arrays of the current length whose maximum is j and search cost is c
        vector<vector<long long>> dp(m + 1, vector<long long>(k + 1, 0));
        for (int j = 1; j <= m; j++) dp[j][1] = 1;          // length 1
        for (int len = 2; len <= n; len++) {
            vector<vector<long long>> nd(m + 1, vector<long long>(k + 1, 0));
            for (int c = 1; c <= k; c++) {
                long long pre = 0;                           // sum of dp[t][c-1] for t < j
                for (int j = 1; j <= m; j++) {
                    // new element <= j keeps max j and cost c (j choices),
                    // or new element j is a new maximum: came from any smaller max with cost c-1
                    nd[j][c] = (dp[j][c] * j + pre) % MOD;
                    pre = (pre + dp[j][c - 1]) % MOD;
                }
            }
            dp = nd;
        }
        long long ans = 0;
        for (int j = 1; j <= m; j++) ans = (ans + dp[j][k]) % MOD;
        return (int)ans;
    }
};
// ---- tests ----
int brute(int n, int m, int k) {
    int total = 1; for (int i = 0; i < n; i++) total *= m;
    int cnt = 0;
    for (int code = 0; code < total; code++) {
        int t = code, mx = -1, cost = 0;
        for (int i = 0; i < n; i++) { int v = t % m + 1; t /= m; if (v > mx) { mx = v; cost++; } }
        cnt += cost == k;
    }
    return cnt;
}
int main() {
    bool ok = true;
    auto chk = [&](int n, int m, int k, int want, const char* tag) {
        int r = Solution().numOfArrays(n, m, k);
        if (r != want) { ok = false; cout << "FAIL 1420 " << tag << " " << n << " " << m << " " << k << " got " << r << " want " << want << "\n"; }
    };
    chk(2, 3, 1, 6, "ex1");
    chk(5, 2, 3, 0, "ex2");
    chk(9, 1, 1, 1, "ex3");
    for (int n = 1; n <= 6; n++) for (int m = 1; m <= 5; m++) for (int k = 0; k <= n; k++) chk(n, m, k, brute(n, m, k), "brute");
    Solution().numOfArrays(50, 100, 25);
    cout << (ok ? "OK 1420" : "FAIL 1420") << "\n";
}
