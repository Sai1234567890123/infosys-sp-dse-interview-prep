// LC 1808 Maximize Number of Nice Divisors
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const long long MOD = 1e9 + 7;
    long long power(long long b, long long e) {
        long long r = 1; b %= MOD;
        while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
        return r;
    }
public:
    int maxNiceDivisors(int primeFactors) {
        // n = p1^a1 * p2^a2 * ...  with a1+a2+... = primeFactors; nice divisors = a1*a2*...
        // so maximize a product of parts summing to primeFactors: use as many 3s as possible
        long long n = primeFactors;
        if (n <= 3) return n;
        if (n % 3 == 0) return power(3, n / 3);
        if (n % 3 == 1) return power(3, n / 3 - 1) * 4 % MOD;   // 3+1 -> 2+2 is better
        return power(3, n / 3) * 2 % MOD;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    if (Solution().maxNiceDivisors(5) != 6) { ok = false; cout << "FAIL 1808 ex1\n"; }
    if (Solution().maxNiceDivisors(8) != 18) { ok = false; cout << "FAIL 1808 ex2\n"; }
    vector<long long> best(40, 0); best[0] = 1;           // brute: max product partition by DP
    for (int n = 1; n < 40; n++) for (int p = 1; p <= n; p++) best[n] = max(best[n], p * best[n - p]);
    for (int n = 1; n < 40 && ok; n++) if (Solution().maxNiceDivisors(n) != best[n] % 1000000007) { ok = false; cout << "FAIL 1808 brute n=" << n << "\n"; }
    Solution().maxNiceDivisors(1000000000);
    if (ok) cout << "OK 1808\n";
}
