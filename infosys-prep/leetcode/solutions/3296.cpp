// LC 3296 Minimum Number of Seconds to Make Mountain Height Zero
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // largest x with t * x(x+1)/2 <= T
    long long maxUnits(long long T, long long t) {
        long long q = T / t;                                          // need x(x+1)/2 <= q
        long long x = (long long)((sqrtl(8.0L * q + 1) - 1) / 2);
        while (x > 0 && x * (x + 1) / 2 > q) x--;                     // fix floating-point error
        while ((x + 1) * (x + 2) / 2 <= q) x++;
        return x;
    }
public:
    long long minNumberOfSeconds(int mountainHeight, vector<int>& workerTimes) {
        long long H = mountainHeight;
        long long tmin = *min_element(workerTimes.begin(), workerTimes.end());
        long long lo = 1, hi = tmin * H * (H + 1) / 2;   // fastest worker alone always finishes by hi
        while (lo < hi) {                                // binary search on the answer (time T)
            long long mid = lo + (hi - lo) / 2;
            long long done = 0;
            for (int t : workerTimes) {
                done += maxUnits(mid, t);                // each worker works independently within T
                if (done >= H) break;
            }
            if (done >= H) hi = mid; else lo = mid + 1;
        }
        return lo;
    }
};
// ---- tests ----
// brute: try every way to split the height among workers, time = max over workers of t*x(x+1)/2
long long brute(int H, vector<int>& w, int i = 0) {
    if (i == (int)w.size() - 1) return (long long)w[i] * H * (H + 1) / 2;
    long long b = LLONG_MAX;
    for (int x = 0; x <= H; x++) b = min(b, max((long long)w[i] * x * (x + 1) / 2, brute(H - x, w, i + 1)));
    return b;
}
int main() {
    bool ok = true;
    auto check = [&](int H, vector<int> w, long long exp, const char* name) {
        long long r = Solution().minNumberOfSeconds(H, w); if (r != exp) { ok = false; cout << name << " got " << r << " exp " << exp << "\n"; }
    };
    check(4, {2,1,1}, 3, "ex1");
    check(10, {3,2,2,4}, 12, "ex2");
    check(5, {1}, 15, "ex3");
    mt19937 rng(3296);
    for (int it = 0; it < 500 && ok; it++) {
        int H = 1 + rng() % 10, n = 1 + rng() % 3; vector<int> w(n); for (auto& x : w) x = 1 + rng() % 6;
        check(H, w, brute(H, w), "brute");
    }
    { vector<int> w{1000000}; check(100000, w, 1000000LL * 100000 * 100001 / 2, "max"); }
    cout << (ok ? "OK 3296" : "FAIL 3296") << "\n";
}
