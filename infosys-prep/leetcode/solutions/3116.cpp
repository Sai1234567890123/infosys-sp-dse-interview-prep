// LC 3116 Kth Smallest Amount With Single Denomination Combination
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long findKthSmallest(vector<int>& coins, int k) {
        int n = coins.size();
        const long long CAP = 4e18;
        // lcm of every non-empty subset (capped: a huge lcm contributes 0 multiples anyway)
        vector<long long> lcmOf(1 << n, 1);
        vector<int> sign(1 << n, 0);
        for (int mask = 1; mask < (1 << n); mask++) {
            int low = __builtin_ctz(mask);
            long long prev = lcmOf[mask & (mask - 1)], c = coins[low];
            long long g = __gcd(prev, c);
            lcmOf[mask] = (prev / g > CAP / c) ? CAP : prev / g * c;
            sign[mask] = (__builtin_popcount(mask) % 2) ? 1 : -1;   // inclusion-exclusion sign
        }
        // count(x) = how many distinct amounts <= x are a multiple of some coin
        auto count = [&](long long x) {
            long long c = 0;
            for (int mask = 1; mask < (1 << n); mask++) c += sign[mask] * (x / lcmOf[mask]);
            return c;
        };
        long long lo = 1, hi = (long long)*min_element(coins.begin(), coins.end()) * k;   // hi always works
        while (lo < hi) {                       // smallest x with count(x) >= k
            long long mid = lo + (hi - lo) / 2;
            if (count(mid) >= k) hi = mid; else lo = mid + 1;
        }
        return lo;
    }
};
// ---- tests ----
long long brute(vector<int>& coins, int k) {
    long long lim = (long long)*min_element(coins.begin(), coins.end()) * k; set<long long> s;
    for (int c : coins) for (long long x = c; x <= lim; x += c) s.insert(x);
    return *next(s.begin(), k - 1);
}
int main() {
    bool ok = true;
    { vector<int> c = {3,6,9}; if (Solution().findKthSmallest(c, 3) != 9) { ok = false; cout << "FAIL 3116 ex1\n"; } }
    { vector<int> c = {5,2}; if (Solution().findKthSmallest(c, 7) != 12) { ok = false; cout << "FAIL 3116 ex2\n"; } }
    mt19937 rng(3116);
    for (int it = 0; it < 300 && ok; it++) {
        int n = rng() % 6 + 1; set<int> st; while ((int)st.size() < n) st.insert(rng() % 25 + 1);
        vector<int> c(st.begin(), st.end()); shuffle(c.begin(), c.end(), rng); int k = rng() % 500 + 1;
        if (Solution().findKthSmallest(c, k) != brute(c, k)) { ok = false; cout << "FAIL 3116 brute\n"; }
    }
    { vector<int> c; for (int i = 11; i <= 25; i++) c.push_back(i); auto t0 = clock(); long long r = Solution().findKthSmallest(c, 2000000000);
      if (r <= 0 || clock() - t0 > 2 * CLOCKS_PER_SEC) { ok = false; cout << "FAIL 3116 big\n"; } }
    if (ok) cout << "OK 3116\n";
}
