// LC 204 Count Primes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countPrimes(int n) {
        if (n < 3) return 0;                      // no primes below 2
        vector<bool> composite(n, false);
        int cnt = 0;
        for (long long i = 2; i < n; i++) {
            if (composite[i]) continue;
            cnt++;                                // i survived all smaller primes -> prime
            for (long long j = i * i; j < n; j += i) composite[j] = true;   // smaller multiples already marked
        }
        return cnt;
    }
};
// ---- tests ----
int brute(int n) { int c = 0; for (int x = 2; x < n; x++) { bool p = true; for (int d = 2; d * d <= x; d++) if (x % d == 0) p = false; c += p; } return c; }
int main() {
    bool ok = true;
    vector<pair<int,int>> ex = {{10, 4}, {0, 0}, {1, 0}};
    for (auto [n, e] : ex) { Solution s; if (s.countPrimes(n) != e) { ok = false; cout << "FAIL 204 example\n"; } }
    for (int n = 0; n <= 3000 && ok; n++) { Solution s; if (s.countPrimes(n) != brute(n)) { ok = false; cout << "FAIL 204 brute n=" << n << "\n"; } }
    { Solution s; if (s.countPrimes(5000000) != 348513) { ok = false; cout << "FAIL 204 big\n"; } }   // pi(5*10^6) = 348513
    if (ok) cout << "OK 204\n";
}
