// LC 629 K Inverse Pairs Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int kInversePairs(int n, int k) {
        const int MOD = 1e9 + 7;
        // dp[j] for i numbers = permutations of 1..i with exactly j inverse pairs.
        // Placing number i at one of i positions adds 0..i-1 new pairs:
        // dp_i[j] = sum of dp_{i-1}[j-t] for t = 0..i-1  (a sliding window sum)
        vector<long long> dp(k + 1, 0);
        dp[0] = 1;
        for (int i = 2; i <= n; i++) {
            vector<long long> nd(k + 1, 0);
            long long window = 0;
            for (int j = 0; j <= k; j++) {
                window = (window + dp[j]) % MOD;                       // add dp[j]
                if (j - i >= 0) window = (window - dp[j - i] + MOD) % MOD;  // drop dp[j-i]
                nd[j] = window;
            }
            dp = nd;
        }
        return dp[k];
    }
};
// ---- tests ----
int brute(int n, int k) {
    vector<int> p(n); iota(p.begin(), p.end(), 1); int c = 0;
    do { int inv = 0; for (int i = 0; i < n; i++) for (int j = i+1; j < n; j++) if (p[i] > p[j]) inv++; if (inv == k) c++; } while (next_permutation(p.begin(), p.end()));
    return c;
}
int main() {
    bool ok = true;
    if (Solution().kInversePairs(3, 0) != 1) { ok = false; printf("FAIL 629 ex1\n"); }
    if (Solution().kInversePairs(3, 1) != 2) { ok = false; printf("FAIL 629 ex2\n"); }
    for (int n = 1; n <= 7; n++) for (int k = 0; k <= 22; k++) if (Solution().kInversePairs(n, k) != brute(n, k)) { ok = false; printf("FAIL 629 brute %d %d\n", n, k); }
    Solution().kInversePairs(1000, 1000);
    if (ok) printf("OK 629\n");
}
