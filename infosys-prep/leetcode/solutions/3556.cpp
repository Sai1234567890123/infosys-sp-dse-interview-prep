// LC 3556 Sum of Largest Prime Substrings
#include <bits/stdc++.h>
using namespace std;
class Solution {
    bool isPrime(long long x) {
        if (x < 2) return false;
        for (long long d = 2; d * d <= x; d++) if (x % d == 0) return false;   // trial division up to sqrt(x)
        return true;
    }
public:
    long long sumOfLargestPrimes(string s) {
        int n = s.size();
        set<long long> primes;                       // unique primes, kept sorted
        for (int i = 0; i < n; i++) {
            long long v = 0;
            for (int j = i; j < n; j++) {
                v = v * 10 + (s[j] - '0');           // value of s[i..j] (leading zeros vanish naturally)
                if (isPrime(v)) primes.insert(v);
            }
        }
        long long sum = 0; int taken = 0;
        for (auto it = primes.rbegin(); it != primes.rend() && taken < 3; ++it, ++taken) sum += *it;
        return sum;
    }
};
// ---- tests ----
long long brute(const string& s) {
    // sieve-free check: compare with set built by stoll on every substring
    int n = s.size(); set<long long> pr;
    for (int i = 0; i < n; i++) for (int len = 1; i + len <= n; len++) {
        long long v = stoll(s.substr(i, len)); bool p = v >= 2;
        for (long long d = 2; d < v && d <= 2000 && p; d++) if (v % d == 0) p = false;
        if (p) pr.insert(v);
    }
    vector<long long> a(pr.rbegin(), pr.rend()); long long r = 0; for (int i = 0; i < (int)a.size() && i < 3; i++) r += a[i];
    return r;
}
int main() {
    bool ok = true;
    ok &= Solution().sumOfLargestPrimes("12234") == 1469;
    ok &= Solution().sumOfLargestPrimes("111") == 11;
    ok &= Solution().sumOfLargestPrimes("0000") == 0;
    ok &= Solution().sumOfLargestPrimes("9999999967") == 10000010901LL;   // 9999999967 + 9967 + 967
    mt19937 rng(30);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6; string s(n, '0'); for (auto& c : s) c = '0' + rng() % 10;   // values < 1e6 so d <= 2000 suffices
        if (Solution().sumOfLargestPrimes(s) != brute(s)) ok = false;
    }
    cout << (ok ? "OK 3556" : "FAIL 3556") << "\n";
}
