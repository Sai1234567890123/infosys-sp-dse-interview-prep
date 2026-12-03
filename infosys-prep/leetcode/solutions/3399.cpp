// LC 3399 Smallest Substring With Identical Characters II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minLength(string s, int numOps) {
        int n = s.size();
        // Fewest flips so that no run of equal characters is longer than L.
        auto flipsFor = [&](int L) {
            if (L == 1) {                                    // must become 0101... or 1010...
                int a = 0;
                for (int i = 0; i < n; i++) a += (s[i] - '0') != (i % 2);
                return min(a, n - a);
            }
            int ops = 0;
            for (int i = 0; i < n; ) {
                int j = i; while (j < n && s[j] == s[i]) j++;
                ops += (j - i) / (L + 1);                    // flips inside the run to cut it into pieces <= L
                i = j;
            }
            return ops;
        };
        // larger L never needs more flips -> binary search the smallest L that fits the budget
        int lo = 1, hi = n;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (flipsFor(mid) <= numOps) hi = mid; else lo = mid + 1;
        }
        return lo;
    }
};
// ---- tests ----
int brute(const string& s, int ops) {
    int n = s.size(), best = n;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (__builtin_popcount(mask) > ops) continue;
        string t = s; for (int i = 0; i < n; i++) if (mask >> i & 1) t[i] ^= 1;
        int run = 1, mx = 1; for (int i = 1; i < n; i++) { run = t[i] == t[i-1] ? run + 1 : 1; mx = max(mx, run); }
        best = min(best, mx);
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().minLength("000001", 1) == 2;
    ok &= Solution().minLength("0000", 2) == 1;
    ok &= Solution().minLength("0101", 0) == 1;
    mt19937 rng(39);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12, ops = rng() % (n + 1); string s(n, '0'); for (auto &c : s) c = (rng() % 3 == 0) ? '1' : '0';
        if (Solution().minLength(s, ops) != brute(s, ops)) { ok = false; cout << s << " " << ops << "\n"; }
    }
    cout << (ok ? "OK 3399" : "FAIL 3399") << "\n";
}
