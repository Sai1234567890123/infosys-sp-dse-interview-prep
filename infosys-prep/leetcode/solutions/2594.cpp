// LC 2594 Minimum Time to Repair Cars
#include <bits/stdc++.h>
using namespace std;
class Solution {
    long long isqrt(long long v) {                     // exact floor(sqrt(v))
        long long r = sqrtl((long double)v);
        while (r * r > v) r--;
        while ((r + 1) * (r + 1) <= v) r++;
        return r;
    }
public:
    long long repairCars(vector<int>& ranks, int cars) {
        // In time T a mechanic of rank r repairs floor(sqrt(T / r)) cars; this is monotone in T.
        long long lo = 1, hi = (long long)*min_element(ranks.begin(), ranks.end()) * cars * cars;  // best mechanic alone
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2, done = 0;
            for (int r : ranks) { done += isqrt(mid / r); if (done >= cars) break; }
            if (done >= cars) hi = mid; else lo = mid + 1;  // smallest T that is enough
        }
        return lo;
    }
};
// ---- tests ----
long long brute(vector<int>& rk, int cars) {
    for (long long T = 1; ; T++) { long long d = 0; for (int r : rk) { long long k = 0; while (r * (k + 1) * (k + 1) <= T) k++; d += k; } if (d >= cars) return T; }
}
int main() {
    bool ok = true;
    vector<int> a{4,2,3,1}, b{5,1,8};
    ok &= Solution().repairCars(a, 10) == 16;
    ok &= Solution().repairCars(b, 6) == 16;
    vector<int> big(1, 100); ok &= Solution().repairCars(big, 1000000) == 100000000000000LL;
    mt19937 rng(15);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 5, cars = 1 + rng() % 15; vector<int> rk(n); for (auto &r : rk) r = 1 + rng() % 10;
        if (Solution().repairCars(rk, cars) != brute(rk, cars)) ok = false;
    }
    cout << (ok ? "OK 2594" : "FAIL 2594") << "\n";
}
