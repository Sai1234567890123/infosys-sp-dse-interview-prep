// LC 887 Super Egg Drop
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int superEggDrop(int k, int n) {
        // Flip the question: f[e] = most floors we can fully resolve with m moves and e eggs.
        // Drop once: if it breaks we resolve f_old[e-1] floors below, if not f_old[e] floors above,
        // plus the floor we dropped from: f[m][e] = f[m-1][e-1] + f[m-1][e] + 1.
        vector<long long> f(k + 1, 0);
        int m = 0;
        while (f[k] < n) {
            m++;
            for (int e = k; e >= 1; e--) f[e] = f[e] + f[e - 1] + 1;   // go down so f[e-1] is still the old value
        }
        return m;
    }
};
// ---- tests ----
int brute(int k, int n) { // classic dp[e][f] = min moves with e eggs and f floors, O(k n^2)
    vector<vector<int>> dp(k + 1, vector<int>(n + 1, 0));
    for (int f = 1; f <= n; f++) dp[1][f] = f;
    for (int e = 2; e <= k; e++)
        for (int f = 1; f <= n; f++) {
            dp[e][f] = INT_MAX;
            for (int x = 1; x <= f; x++) dp[e][f] = min(dp[e][f], 1 + max(dp[e - 1][x - 1], dp[e][f - x]));
        }
    return dp[k][n];
}
int main() {
    bool ok = true;
    vector<int> ks = {1, 2, 3}, ns = {2, 6, 14}, out = {2, 3, 4};
    for (int i = 0; i < 3; i++) if (Solution().superEggDrop(ks[i], ns[i]) != out[i]) { ok = false; cout << "FAIL 887 ex" << i + 1 << "\n"; }
    mt19937 rng(30);
    for (int t = 0; t < 300 && ok; t++) {
        int k = rng() % 5 + 1, n = rng() % 80 + 1;
        if (Solution().superEggDrop(k, n) != brute(k, n)) { ok = false; cout << "FAIL 887 brute\n"; }
    }
    if (Solution().superEggDrop(100, 10000) != 14 || Solution().superEggDrop(1, 10000) != 10000) { ok = false; cout << "FAIL 887 big\n"; }
    if (ok) cout << "OK 887\n";
}
