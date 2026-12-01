// LC 2187 Minimum Time to Complete Trips
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minimumTime(vector<int>& time, int totalTrips) {
        auto trips = [&](long long t) {         // trips done by time t (stop early to avoid overflow)
            long long s = 0;
            for (int x : time) { s += t / x; if (s >= totalTrips) break; }
            return s;
        };
        long long lo = 1, hi = (long long)*min_element(time.begin(), time.end()) * totalTrips;   // fastest bus alone suffices
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;
            if (trips(mid) >= totalTrips) hi = mid;
            else lo = mid + 1;
        }
        return lo;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{1,2,3}; ok &= Solution().minimumTime(a, 5) == 3; }
    { vector<int> a{2}; ok &= Solution().minimumTime(a, 1) == 2; }
    mt19937 rng(2187);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 5; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 10;
        int T = 1 + rng() % 30; long long e = 1;
        while (true) { long long s = 0; for (int x : a) s += e / x; if (s >= T) break; e++; }
        if (Solution().minimumTime(a, T) != e) { ok = false; cout << "FAIL 2187 brute\n"; }
    }
    cout << (ok ? "OK 2187" : "FAIL 2187") << "\n";
}
