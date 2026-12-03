// LC 2165 Smallest Value of the Rearranged Number
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long smallestNumber(long long num) {
        if (num == 0) return 0;
        bool neg = num < 0;
        string d = to_string(neg ? -num : num);
        if (neg) {
            sort(d.rbegin(), d.rend());          // negative: largest magnitude is the smallest value
            return -stoll(d);
        }
        sort(d.begin(), d.end());                // positive: digits ascending ...
        int i = 0;
        while (d[i] == '0') i++;
        swap(d[0], d[i]);                        // ... but the smallest non-zero digit goes in front
        return stoll(d);
    }
};
// ---- tests ----
long long brute(long long num) {
    bool neg = num < 0; string d = to_string(neg ? -num : num); sort(d.begin(), d.end());
    long long best = LLONG_MAX;
    do { if (d.size() > 1 && d[0] == '0') continue; long long v = stoll(d) * (neg ? -1 : 1); best = min(best, v); } while (next_permutation(d.begin(), d.end()));
    return best;
}
int main() {
    bool ok = true;
    { Solution s; if (s.smallestNumber(310) != 103) { ok = false; cout << "FAIL 2165 ex1\n"; } }
    { Solution s; if (s.smallestNumber(-7605) != -7650) { ok = false; cout << "FAIL 2165 ex2\n"; } }
    { Solution s; if (s.smallestNumber(0) != 0 || s.smallestNumber(-1000000000000000LL) != -1000000000000000LL) { ok = false; cout << "FAIL 2165 edge\n"; } }
    mt19937 rng(2165);
    for (int it = 0; it < 500 && ok; it++) {
        int len = rng() % 7 + 1; long long v = 0;
        for (int i = 0; i < len; i++) v = v * 10 + (rng() % 3 == 0 ? 0 : rng() % 10);
        if (rng() % 2) v = -v;
        Solution s; if (s.smallestNumber(v) != brute(v)) { ok = false; cout << "FAIL 2165 brute " << v << "\n"; }
    }
    if (ok) cout << "OK 2165\n";
}
