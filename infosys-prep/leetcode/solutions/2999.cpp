// LC 2999 Count the Number of Powerful Integers
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // how many x in [1, N] end with s and have every digit <= limit
    long long countUpTo(long long N, int limit, const string& s) {
        string t = to_string(N);
        int p = (int)t.size() - (int)s.size();        // free prefix length
        if (p < 0) return 0;
        vector<long long> pw(p + 1, 1);               // pw[i] = (limit+1)^i
        for (int i = 1; i <= p; i++) pw[i] = pw[i - 1] * (limit + 1);
        long long total = 0;
        for (int i = 0; i < p; i++) {                 // walk the prefix digits of N while staying tight
            int d = t[i] - '0';
            // put a smaller allowed digit here: the rest of the prefix is free
            total += (long long)min(d, limit + 1) * pw[p - i - 1];
            if (d > limit) return total;              // cannot copy N's digit, tight path ends
        }
        if (t.substr(p) >= s) total++;                // prefix equals N's prefix: suffix s must not exceed N's
        return total;
    }
public:
    long long numberOfPowerfulInt(long long start, long long finish, int limit, string s) {
        return countUpTo(finish, limit, s) - countUpTo(start - 1, limit, s);
    }
};
// ---- tests ----
long long brute(long long a, long long b, int limit, string s) {
    long long c = 0;
    for (long long x = a; x <= b; x++) {
        string t = to_string(x);
        if (t.size() < s.size() || t.compare(t.size() - s.size(), s.size(), s) != 0) continue;
        bool ok = true; for (char ch : t) if (ch - '0' > limit) ok = false;
        c += ok;
    }
    return c;
}
int main() {
    bool good = true;
    auto check = [&](long long a, long long b, int lim, string s, long long exp) {
        long long got = Solution().numberOfPowerfulInt(a, b, lim, s);
        if (got != exp) { good = false; printf("FAIL 2999 [%lld,%lld] lim %d s %s got %lld exp %lld\n", a, b, lim, s.c_str(), got, exp); }
    };
    check(1, 6000, 4, "124", 5);
    check(15, 215, 6, "10", 2);
    check(1000, 2000, 4, "3000", 0);
    mt19937 rng(48);
    for (int t = 0; t < 400 && good; t++) {
        long long b = 1 + rng() % 30000, a = 1 + rng() % b;
        int lim = 1 + rng() % 9;
        int len = 1 + rng() % min<int>(3, to_string(b).size());
        string s; s += char('1' + rng() % lim);
        while ((int)s.size() < len) s += char('0' + rng() % (lim + 1));
        check(a, b, lim, s, brute(a, b, lim, s));
    }
    if (good) puts("OK 2999");
}
