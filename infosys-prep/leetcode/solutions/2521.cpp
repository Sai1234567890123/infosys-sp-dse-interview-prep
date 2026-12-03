// LC 2521 Distinct Prime Factors of Product of Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int distinctPrimeFactors(vector<int>& nums) {
        // primes of the product = union of primes of each element (never build the product)
        set<int> primes;
        for (int x : nums) {
            for (int p = 2; p * p <= x; p++) {   // trial division up to sqrt(x)
                if (x % p == 0) {
                    primes.insert(p);
                    while (x % p == 0) x /= p;
                }
            }
            if (x > 1) primes.insert(x);         // leftover factor is a prime
        }
        return primes.size();
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int c = 0;
    for (int p = 2; p <= 1000; p++) {
        bool prime = true; for (int d = 2; d < p; d++) if (p % d == 0) prime = false;
        if (!prime) continue;
        bool divides = false; for (int x : a) if (x % p == 0) divides = true;
        c += divides;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{2,4,3,7,10,6}; ok &= Solution().distinctPrimeFactors(a) == 4; }
    { vector<int> a{2,4,8,16}; ok &= Solution().distinctPrimeFactors(a) == 1; }
    mt19937 rng(157);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 8; vector<int> a(n); for (auto& x : a) x = 2 + rng() % 999;
        if (Solution().distinctPrimeFactors(a) != brute(a)) { ok = false; cout << "FAIL 2521 case\n"; }
    }
    cout << (ok ? "OK 2521" : "FAIL 2521") << "\n";
}
