// LC 518 Coin Change II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int change(int amount, vector<int>& coins) {
        // dp[a] = number of combinations that sum to a; unsigned avoids overflow UB in
        // intermediate cells (the final answer is guaranteed to fit in int)
        vector<unsigned long long> dp(amount + 1, 0);
        dp[0] = 1;
        for (int c : coins)                       // coins outer -> each combination counted once
            for (int a = c; a <= amount; a++)     // forward loop -> coin can be reused
                dp[a] += dp[a - c];
        return (int)dp[amount];
    }
};
// ---- tests ----
int brute(int amt, const vector<int>& cs, int i) {
    if (amt == 0) return 1;
    if (i == (int)cs.size()) return 0;
    int r = 0;
    for (int u = 0; u * cs[i] <= amt; u++) r += brute(amt - u * cs[i], cs, i + 1);
    return r;
}
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,2,5}, b = {2}, c = {10};
    ok &= sol.change(5, a) == 4;
    ok &= sol.change(3, b) == 0;
    ok &= sol.change(10, c) == 1;
    mt19937 rng(59);
    for (int t = 0; t < 300 && ok; t++) {
        int m = rng() % 4 + 1; set<int> s; while ((int)s.size() < m) s.insert(rng() % 8 + 1);
        vector<int> cs(s.begin(), s.end()); int amt = rng() % 25;
        if (sol.change(amt, cs) != brute(amt, cs, 0)) ok = false;
    }
    puts(ok ? "OK 518" : "FAIL 518");
}
