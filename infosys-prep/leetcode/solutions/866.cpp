// LC 866 Prime Palindrome
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int primePalindrome(int n) {
        auto isPrime = [](int x) {
            if (x < 2) return false;
            for (int d = 2; (long long)d * d <= x; d++) if (x % d == 0) return false;
            return true;
        };
        if (n >= 8 && n <= 11) return 11;           // 11 is the only even-length prime palindrome
        // Even-length palindromes are divisible by 11, so only odd lengths need checking.
        // Build them from their left half "root": root=123 -> 12321, in increasing order.
        for (int root = 1; root < 100000; root++) {
            string left = to_string(root), right = left.substr(0, left.size() - 1);
            reverse(right.begin(), right.end());
            int pal = stoi(left + right);
            if (pal >= n && isPrime(pal)) return pal;
        }
        return -1;
    }
};
// ---- tests ----
bool isP(int x) { if (x < 2) return false; for (int d = 2; (long long)d * d <= x; d++) if (x % d == 0) return false; return true; }
bool isPal(int x) { string s = to_string(x); return s == string(s.rbegin(), s.rend()); }
int brute(int n) { for (int x = n;; x++) if (isPal(x) && isP(x)) return x; }
int main() {
    bool ok = true;
    ok &= Solution().primePalindrome(6) == 7;
    ok &= Solution().primePalindrome(8) == 11;
    ok &= Solution().primePalindrome(13) == 101;
    for (int n = 1; n <= 2000 && ok; n++) ok &= Solution().primePalindrome(n) == brute(n);
    mt19937 rng(151);
    for (int it = 0; it < 200 && ok; it++) { int n = 1 + rng() % 1100000; ok &= Solution().primePalindrome(n) == brute(n); }
    ok &= Solution().primePalindrome(100000000) == 100030001;
    ok &= Solution().primePalindrome(9989900) == 100030001;
    cout << (ok ? "OK 866" : "FAIL 866") << "\n";
}
