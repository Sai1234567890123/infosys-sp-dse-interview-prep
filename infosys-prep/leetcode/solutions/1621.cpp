// LC 1621 Number of Sets of K Non-Overlapping Line Segments
#include <bits/stdc++.h>
using namespace std;
class Solution {
    const long long MOD = 1e9 + 7;
    long long power(long long b, long long e) { long long r = 1; b %= MOD; for (; e; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD; return r; }
public:
    int numberOfSets(int n, int k) {
        // Stars and bars: answer = C(n + k - 1, 2k).
        // Add k-1 extra points so shared endpoints become distinct; then a set of segments
        // is just a choice of 2k distinct points out of n + k - 1.
        int N = n + k - 1, R = 2 * k;
        long long num = 1, den = 1;
        for (int i = 0; i < R; i++) { num = num * (N - i) % MOD; den = den * (i + 1) % MOD; }
        return num * power(den, MOD - 2) % MOD;      // divide via Fermat inverse
    }
};
// ---- tests ----
int dpBrute(int n, int k) {   // dp over points: open[i][j] (a segment is open at point i) / closed[i][j]
    const int MOD = 1e9 + 7;
    vector<vector<long long>> free_(n, vector<long long>(k + 1, 0)), open(n, vector<long long>(k + 1, 0));
    free_[0][0] = 1;                       // at point 0, no segment in progress
    open[0][1] = 1;                        // start segment 1 at point 0
    for (int i = 1; i < n; i++) for (int j = 0; j <= k; j++) {
        // free at i: previous free, or previous open segment ends at i
        free_[i][j] = (free_[i-1][j] + open[i-1][j]) % MOD;
        // open at i (a segment covers i and continues): continue previous, or start new at i
        open[i][j] = open[i-1][j];
        if (j > 0) open[i][j] = (open[i][j] + free_[i-1][j-1] + open[i-1][j-1]) % MOD;
    }
    return free_[n-1][k];
}
int main() {
    bool ok = true;
    ok &= Solution().numberOfSets(4, 2) == 5;
    ok &= Solution().numberOfSets(3, 1) == 3;
    ok &= Solution().numberOfSets(30, 7) == 796297179;
    for (int n = 2; n <= 60 && ok; n++) for (int k = 1; k < n; k++)
        if (Solution().numberOfSets(n, k) != dpBrute(n, k)) { ok = false; cout << "FAIL 1621 brute " << n << " " << k << "\n"; }
    cout << (ok ? "OK 1621" : "FAIL 1621") << "\n";
}
