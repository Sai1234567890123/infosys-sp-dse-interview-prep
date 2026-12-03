// LC 479 Largest Palindrome Product
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int largestPalindrome(int n) {
        if (n == 1) return 9;                      // 3 * 3 = 9 (single-digit palindromes)
        long long upper = 1, lower;
        for (int i = 0; i < n; i++) upper *= 10;
        lower = upper / 10; upper -= 1;            // n-digit numbers are [10^(n-1), 10^n - 1]
        // for n >= 2 the answer has 2n digits, so it is fixed by its left half: try halves from big to small
        for (long long left = upper; left >= lower; left--) {
            long long p = left;
            for (long long t = left; t > 0; t /= 10) p = p * 10 + t % 10;   // mirror -> 2n-digit palindrome
            for (long long i = upper; i * i >= p; i--)                        // i is the larger factor
                if (p % i == 0) return (int)(p % 1337);                       // p / i <= i <= upper, and >= lower
        }
        return -1;
    }
};
// ---- tests ----
long long bruteMax(int n) {                        // all pairs, with pruning
    long long hi = 1; for (int i = 0; i < n; i++) hi *= 10; long long lo = hi / 10; hi--;
    long long best = 0;
    for (long long a = hi; a >= lo; a--) {
        if (a * hi <= best) break;
        for (long long b = hi; b >= a; b--) {
            long long p = a * b; if (p <= best) break;
            string s = to_string(p), r = s; reverse(r.begin(), r.end());
            if (s == r) best = p;
        }
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().largestPalindrome(2) == 987;
    ok &= Solution().largestPalindrome(1) == 9;
    for (int n = 1; n <= 4; n++) ok &= Solution().largestPalindrome(n) == (int)(bruteMax(n) % 1337);
    int known[9] = {0, 9, 987, 123, 597, 677, 1218, 877, 475};   // published answers for n = 1..8
    for (int n = 1; n <= 8; n++) ok &= Solution().largestPalindrome(n) == known[n];
    cout << (ok ? "OK 479" : "FAIL 479") << "\n";
}
