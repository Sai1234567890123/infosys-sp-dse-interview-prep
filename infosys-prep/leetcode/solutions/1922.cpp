// LC 1922 Count Good Numbers
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const long long MOD = 1e9 + 7;
    long long power(long long b, long long e) {      // fast exponentiation by squaring
        long long r = 1; b %= MOD;
        while (e > 0) {
            if (e & 1) r = r * b % MOD;
            b = b * b % MOD;
            e >>= 1;
        }
        return r;
    }
public:
    int countGoodNumbers(long long n) {
        long long evenPos = (n + 1) / 2, oddPos = n / 2;   // indices 0,2,4.. and 1,3,5..
        return (int)(power(5, evenPos) * power(4, oddPos) % MOD);  // 5 even digits, 4 primes
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().countGoodNumbers(1) == 5;
    ok &= Solution().countGoodNumbers(4) == 400;
    ok &= Solution().countGoodNumbers(50) == 564908303;
    if (!ok) { cout << "FAIL 1922 examples\n"; return 0; }
    for (int n = 1; n <= 6; n++) {           // enumerate all digit strings of length n
        long long lim = 1, cnt = 0; for (int i = 0; i < n; i++) lim *= 10;
        for (long long v = 0; v < lim; v++) {
            string s = to_string(v); s = string(n - s.size(), '0') + s; bool g = true;
            for (int i = 0; i < n && g; i++) { int d = s[i] - '0';
                if (i % 2 == 0) g = d % 2 == 0; else g = (d == 2 || d == 3 || d == 5 || d == 7); }
            cnt += g;
        }
        if (Solution().countGoodNumbers(n) != cnt) { cout << "FAIL 1922 brute\n"; return 0; }
    }
    cout << "OK 1922\n";
}
