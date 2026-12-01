// LC 1870 Minimum Speed to Arrive on Time
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minSpeedOnTime(vector<int>& dist, double hour) {
        int n = dist.size();
        long long H = llround(hour * 100);      // work in hundredths to avoid float errors
        if (H <= 100LL * (n - 1)) return -1;    // each of the first n-1 rides takes at least 1 hour
        auto fits = [&](long long v) {
            long long whole = 0;                // first n-1 rides are rounded up to whole hours
            for (int i = 0; i + 1 < n; i++) whole += (dist[i] + v - 1) / v;
            if (whole * 100 > H) return false;
            // whole + dist[last]/v <= H/100  <=>  (whole*v + last)*100 <= H*v
            return (whole * v + dist[n - 1]) * 100 <= H * v;
        };
        long long lo = 1, hi = 10000000;        // the answer never exceeds 10^7
        if (!fits(hi)) return -1;
        while (lo < hi) {
            long long mid = (lo + hi) / 2;
            if (fits(mid)) hi = mid;
            else lo = mid + 1;
        }
        return (int)lo;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> d{1,3,2}; ok &= Solution().minSpeedOnTime(d, 6) == 1; }
    { vector<int> d{1,3,2}; ok &= Solution().minSpeedOnTime(d, 2.7) == 3; }
    { vector<int> d{1,3,2}; ok &= Solution().minSpeedOnTime(d, 1.9) == -1; }
    { vector<int> d{1,1,100000}; ok &= Solution().minSpeedOnTime(d, 2.01) == 10000000; }
    mt19937 rng(1870);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 4; vector<int> d(n); for (auto& x : d) x = 1 + rng() % 20;
        int H = 100 + rng() % 600; double hour = H / 100.0;
        int e = -1;
        for (int v = 1; v <= 2000 && e == -1; v++) {   // brute: exact rational check, smallest v
            long long whole = 0; for (int i = 0; i + 1 < n; i++) whole += (d[i] + v - 1) / v;
            if ((whole * v + d[n - 1]) * 100 <= (long long)H * v) e = v;
        }
        if (Solution().minSpeedOnTime(d, hour) != e) { ok = false; cout << "FAIL 1870 brute\n"; }
    }
    cout << (ok ? "OK 1870" : "FAIL 1870") << "\n";
}
