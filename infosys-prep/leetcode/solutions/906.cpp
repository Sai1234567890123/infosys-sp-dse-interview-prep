// LC 906 Super Palindromes
#include <bits/stdc++.h>
using namespace std;
class Solution {
    bool isPal(unsigned long long x) {
        string s = to_string(x);
        return equal(s.begin(), s.begin() + s.size() / 2, s.rbegin());
    }
public:
    int superpalindromesInRange(string left, string right) {
        unsigned long long L = stoull(left), R = stoull(right);
        int cnt = 0;
        // the root p is a palindrome below 10^9, so it is built from a "half" below 10^5
        for (int half = 1; half < 100000; half++) {
            string h = to_string(half), rv(h.rbegin(), h.rend());
            for (int odd = 0; odd < 2; odd++) {
                // even length: h + reverse(h); odd length: h + reverse(h) without its first char
                string ps = h + (odd ? rv.substr(1) : rv);
                if (ps.size() > 9) continue;                     // p >= 10^9 -> p^2 >= 10^18 > R
                unsigned long long p = stoull(ps), sq = p * p;
                if (sq >= L && sq <= R && isPal(sq)) cnt++;
            }
        }
        return cnt;
    }
};
// ---- tests ----
int brute(long long L, long long R) {
    auto pal = [](long long x) { string s = to_string(x); return s == string(s.rbegin(), s.rend()); };
    int c = 0;
    for (long long p = 1; p * p <= R; p++) if (p * p >= L && pal(p) && pal(p * p)) c++;
    return c;
}
int main() {
    bool ok = true;
    auto check = [&](string l, string r, int exp, const char* name) {
        int got = Solution().superpalindromesInRange(l, r); if (got != exp) { ok = false; cout << name << " got " << got << " exp " << exp << "\n"; }
    };
    check("4", "1000", 4, "ex1");
    check("1", "2", 1, "ex2");
    mt19937_64 rng(906);
    for (int it = 0; it < 150 && ok; it++) {
        long long R = 1 + rng() % 10000000000LL, L = 1 + rng() % R;
        check(to_string(L), to_string(R), brute(L, R), "brute");
    }
    check("1", "999999999999999999", 70, "full");   // 70 = value from a one-off full brute-force run
    cout << (ok ? "OK 906" : "FAIL 906") << "\n";
}
