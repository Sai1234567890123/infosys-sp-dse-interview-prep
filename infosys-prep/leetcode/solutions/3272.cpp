// LC 3272 Find the Count of Good Integers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long countGoodIntegers(int n, int k) {
        long long fact[11] = {1};
        for (int i = 1; i <= 10; i++) fact[i] = fact[i - 1] * i;
        int half = (n + 1) / 2;
        int lo = 1; for (int i = 1; i < half; i++) lo *= 10;   // first half has no leading zero
        set<string> seen;                                     // digit multisets already counted
        long long total = 0;
        for (int h = lo; h < lo * 10; h++) {
            string s = to_string(h), t = s;
            reverse(t.begin(), t.end());
            string pal = s + t.substr(n % 2);                 // mirror; skip middle digit when n is odd
            if (stoll(pal) % k) continue;                     // must be divisible by k
            string key = pal; sort(key.begin(), key.end());
            if (!seen.insert(key).second) continue;
            int c[10] = {0}; for (char ch : key) c[ch - '0']++;
            long long perm = fact[n];                         // arrangements of this multiset
            for (int d = 0; d < 10; d++) perm /= fact[c[d]];
            if (c[0] > 0) {                                   // remove arrangements with a leading zero
                long long z = fact[n - 1];
                for (int d = 0; d < 10; d++) z /= fact[c[d] - (d == 0)];
                perm -= z;
            }
            total += perm;
        }
        return total;
    }
};
// ---- tests ----
long long brute(int n, int k) {   // check every n-digit number (small n only)
    long long lo = 1; for (int i = 1; i < n; i++) lo *= 10;
    set<string> good;   // multisets that can form a k-palindrome without leading zero
    for (long long x = lo; x < lo * 10; x++) { string s = to_string(x), r = s; reverse(r.begin(), r.end()); if (s == r && x % k == 0) { sort(s.begin(), s.end()); good.insert(s); } }
    long long c = 0;
    for (long long x = lo; x < lo * 10; x++) { string s = to_string(x); sort(s.begin(), s.end()); c += good.count(s); }
    return c;
}
int main() {
    bool ok = true;
    ok &= Solution().countGoodIntegers(3, 5) == 27;
    ok &= Solution().countGoodIntegers(1, 4) == 2;
    ok &= Solution().countGoodIntegers(5, 6) == 2468;
    if (!ok) { cout << "FAIL 3272 examples\n"; return 0; }
    for (int n = 1; n <= 5; n++) for (int k = 1; k <= 9; k++)
        if (Solution().countGoodIntegers(n, k) != brute(n, k)) { cout << "FAIL 3272 brute " << n << " " << k << "\n"; return 0; }
    cout << "OK 3272\n";
}
