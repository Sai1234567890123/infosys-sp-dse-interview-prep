// LC 1686 Stone Game VI
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int stoneGameVI(vector<int>& aliceValues, vector<int>& bobValues) {
        int n = aliceValues.size();
        // taking stone i gains a[i] for you AND denies b[i] to the opponent,
        // so its true worth to either player is a[i] + b[i]
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int x, int y) {
            return aliceValues[x] + bobValues[x] > aliceValues[y] + bobValues[y];
        });
        int diff = 0;                                   // Alice - Bob
        for (int t = 0; t < n; t++) {
            if (t % 2 == 0) diff += aliceValues[idx[t]];   // Alice's turn
            else diff -= bobValues[idx[t]];                // Bob's turn
        }
        return (diff > 0) - (diff < 0);
    }
};
// ---- tests ----
int brute(const vector<int>& a, const vector<int>& b) {
    int n = a.size();
    vector<int> dp(1 << n, 0);   // dp[mask] = best (current player - other) on remaining stones
    for (int mask = 1; mask < (1 << n); mask++) {
        int taken = n - __builtin_popcount(mask);
        bool alice = taken % 2 == 0;
        int best = INT_MIN;
        for (int i = 0; i < n; i++) if (mask >> i & 1) best = max(best, (alice ? a[i] : b[i]) - dp[mask ^ (1 << i)]);
        dp[mask] = best;
    }
    int d = dp[(1 << n) - 1];
    return (d > 0) - (d < 0);
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, vector<int> b, int want, const char* tag) {
        int r = Solution().stoneGameVI(a, b);
        if (r != want) { ok = false; cout << "FAIL 1686 " << tag << " got " << r << " want " << want << "\n"; }
    };
    chk({1,3}, {2,1}, 1, "ex1");
    chk({1,2}, {3,1}, 0, "ex2");
    chk({2,4,3}, {1,6,7}, -1, "ex3");
    mt19937 rng(41);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 9;
        vector<int> a(n), b(n);
        for (auto& x : a) x = 1 + rng() % 6;
        for (auto& x : b) x = 1 + rng() % 6;
        chk(a, b, brute(a, b), "brute");
    }
    cout << (ok ? "OK 1686" : "FAIL 1686") << "\n";
}
