// LC 1883 Minimum Skips to Arrive at Meeting On Time
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minSkips(vector<int>& dist, int speed, int hoursBefore) {
        int n = dist.size();
        // Work in units of 1/speed hours so every time is an integer (no floating point).
        // dp[j] = minimum time (scaled) after the current road using j skips.
        const long long INF = LLONG_MAX / 4;
        vector<long long> dp(n + 1, INF);
        dp[0] = 0;
        for (int i = 0; i < n; i++) {
            vector<long long> nd(n + 1, INF);
            for (int j = 0; j <= i; j++) {
                if (dp[j] >= INF) continue;
                long long t = dp[j] + dist[i];
                if (i == n - 1) { nd[j] = min(nd[j], t); continue; }   // no rest after last road
                nd[j] = min(nd[j], (t + speed - 1) / speed * speed);   // rest: round up to whole hour
                nd[j + 1] = min(nd[j + 1], t);                         // skip the rest
            }
            dp = nd;
        }
        long long limit = (long long)hoursBefore * speed;
        for (int j = 0; j <= n; j++)
            if (dp[j] <= limit) return j;
        return -1;
    }
};
// ---- tests ----
int brute(const vector<int>& d, int sp, int hb) {
    int n = d.size(), best = -1;
    for (int mask = 0; mask < (1 << max(0, n - 1)); mask++) {   // bit i = skip rest after road i
        long long t = 0;
        for (int i = 0; i < n; i++) {
            t += d[i];
            if (i < n - 1 && !(mask >> i & 1)) t = (t + sp - 1) / sp * sp;
        }
        if (t <= (long long)hb * sp) { int c = __builtin_popcount(mask); if (best < 0 || c < best) best = c; }
    }
    return best;
}
int main() {
    bool ok = true;
    vector<tuple<vector<int>, int, int, int>> tests = {
        {{1,3,2}, 4, 2, 1}, {{7,3,5,5}, 2, 10, 2}, {{7,3,5,5}, 1, 10, -1}};
    for (auto& [d, s, h, exp] : tests) {
        int got = Solution().minSkips(d, s, h);
        if (got != exp) { ok = false; cout << "FAIL 1883 got " << got << " exp " << exp << "\n"; }
    }
    mt19937 rng(1883);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 8 + 1, sp = rng() % 5 + 1, h = rng() % 12 + 1;
        vector<int> d(n); for (auto& x : d) x = rng() % 9 + 1;
        int g = Solution().minSkips(d, sp, h), b = brute(d, sp, h);
        if (g != b) { ok = false; cout << "FAIL 1883 random got " << g << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 1883\n";
}
