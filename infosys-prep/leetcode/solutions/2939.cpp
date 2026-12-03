// LC 2939 Maximum Xor Product
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumXorProduct(long long a, long long b, int n) {
        const long long MOD = 1e9 + 7;
        // bits >= n cannot be changed by x
        long long A = (a >> n) << n, B = (b >> n) << n;
        for (int i = n - 1; i >= 0; i--) {
            long long bit = 1LL << i;
            bool ai = a & bit, bi = b & bit;
            if (ai == bi) { A |= bit; B |= bit; }     // x can make this bit 1 in both numbers
            else if (A > B) B |= bit;                 // one of them gets the 1: give it to the smaller one
            else A |= bit;                            // (sum is fixed, product is larger when balanced)
        }
        return (int)((A % MOD) * (B % MOD) % MOD);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto check = [&](long long a, long long b, int n, long long exp, const char* name) {
        int r = Solution().maximumXorProduct(a, b, n); if (r != exp) { ok = false; cout << name << " got " << r << " exp " << exp << "\n"; }
    };
    check(12, 5, 4, 98, "ex1");
    check(6, 7, 5, 930, "ex2");
    check(1, 6, 3, 12, "ex3");
    mt19937 rng(2939);
    for (int it = 0; it < 500 && ok; it++) {
        long long a = rng() % 4096, b = rng() % 4096; int n = rng() % 11;
        long long best = 0;
        for (long long x = 0; x < (1LL << n); x++) best = max(best, (a ^ x) * (b ^ x));
        check(a, b, n, best % 1000000007, "brute");
    }
    cout << (ok ? "OK 2939" : "FAIL 2939") << "\n";
}
