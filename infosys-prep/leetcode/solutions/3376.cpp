// LC 3376 Minimum Time to Break Locks I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findMinimumTime(vector<int>& strength, int k) {
        int n = strength.size();
        // dp[mask] = min minutes to break the locks in mask; the factor for the next lock
        // depends only on how many are broken: x = 1 + k * popcount(mask)
        vector<long long> dp(1 << n, LLONG_MAX);
        dp[0] = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            if (dp[mask] == LLONG_MAX) continue;
            long long x = 1 + (long long)k * __builtin_popcount(mask);
            for (int i = 0; i < n; i++) {
                if (mask >> i & 1) continue;
                long long t = (strength[i] + x - 1) / x;      // minutes until energy t*x >= strength
                dp[mask | 1 << i] = min(dp[mask | 1 << i], dp[mask] + t);
            }
        }
        return dp[(1 << n) - 1];
    }
};
// ---- tests ----
int brute(vector<int> s, int k) { // try every order, simulating minute by minute
    sort(s.begin(), s.end()); long long best = LLONG_MAX;
    do {
        long long time = 0, x = 1;
        for (int v : s) { long long e = 0; while (e < v) { e += x; time++; } x += k; }
        best = min(best, time);
    } while (next_permutation(s.begin(), s.end()));
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{3,4,1},{2,5,4}}; vector<int> ks = {1, 2}, out = {4, 5};
    for (int i = 0; i < 2; i++) if (Solution().findMinimumTime(in[i], ks[i]) != out[i]) { ok = false; cout << "FAIL 3376 ex" << i + 1 << "\n"; }
    mt19937 rng(17);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 6 + 1, k = rng() % 10 + 1; vector<int> s(n); for (auto& x : s) x = rng() % 60 + 1;
        if (Solution().findMinimumTime(s, k) != brute(s, k)) { ok = false; cout << "FAIL 3376 brute\n"; }
    }
    if (ok) cout << "OK 3376\n";
}
